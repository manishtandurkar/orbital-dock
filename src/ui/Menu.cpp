#include "ui/Menu.h"

#include <imgui.h>

#include <cstdio>

namespace {

constexpr float kButtonWidth = 260.0f;
constexpr float kButtonHeight = 38.0f;

void beginCentredWindow(const char* name, float width)
{
    const ImVec2 display = ImGui::GetIO().DisplaySize;
    ImGui::SetNextWindowPos(ImVec2(display.x * 0.5f, display.y * 0.5f), ImGuiCond_Always, ImVec2(0.5f, 0.5f));
    ImGui::SetNextWindowSize(ImVec2(width, 0.0f), ImGuiCond_Always);
    ImGui::Begin(name, nullptr,
        ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoCollapse
            | ImGuiWindowFlags_NoSavedSettings);
}

void centredText(const char* text, const ImVec4& color, float scale)
{
    ImGui::SetWindowFontScale(scale);
    const float width = ImGui::CalcTextSize(text).x;
    ImGui::SetCursorPosX((ImGui::GetWindowWidth() - width) * 0.5f);
    ImGui::TextColored(color, "%s", text);
    ImGui::SetWindowFontScale(1.0f);
}

bool centredButton(const char* label)
{
    ImGui::SetCursorPosX((ImGui::GetWindowWidth() - kButtonWidth) * 0.5f);
    return ImGui::Button(label, ImVec2(kButtonWidth, kButtonHeight));
}

}

std::string pilotGrade(const MissionSummary& summary)
{
    if (summary.hullFraction >= 0.9f && summary.impacts == 0 && summary.lifeSupportLeftSeconds >= 85.0f) {
        return "S";
    }
    if (summary.hullFraction >= 0.7f && summary.lifeSupportLeftSeconds >= 60.0f) {
        return "A";
    }
    if (summary.hullFraction >= 0.45f) {
        return "B";
    }
    return "C";
}

MenuAction Menu::drawMainMenu(bool audioAvailable)
{
    MenuAction action = MenuAction::None;
    beginCentredWindow("MainMenu", 520.0f);
    ImGui::Spacing();
    centredText("ORBITAL DOCK", ImVec4(0.45f, 0.85f, 1.0f, 1.0f), 2.6f);
    centredText("Fly. Dock. Repair. Survive.", ImVec4(1.0f, 0.65f, 0.25f, 1.0f), 1.1f);
    ImGui::Spacing();
    ImGui::TextWrapped(
        "Station Kepler-7 has a failing hull panel and life support is venting. Pilot the maintenance pod through the "
        "debris field, dock with the rotating station, then step out on EVA and repair the panel before your air runs out.");
    ImGui::Spacing();
    if (centredButton("Start Mission")) {
        action = MenuAction::LevelSelect;
    }
    if (centredButton(showControls_ ? "Hide Controls" : "Controls")) {
        showControls_ = !showControls_;
    }
    if (centredButton("Quit")) {
        action = MenuAction::Quit;
    }
    if (showControls_) {
        ImGui::Separator();
        drawControls();
    }
    if (!audioAvailable) {
        ImGui::Separator();
        ImGui::TextDisabled("No audio device found: sound is disabled.");
    }
    ImGui::End();
    return action;
}

MenuAction Menu::drawLevelSelect(const LevelProgress& progress)
{
    MenuAction action = MenuAction::None;
    beginCentredWindow("LevelSelect", 560.0f);
    ImGui::Spacing();
    centredText("SELECT MISSION", ImVec4(0.45f, 0.85f, 1.0f, 1.0f), 2.0f);
    ImGui::Spacing();
    const auto& levels = allLevels();
    for (int index = 0; index < kLevelCount; ++index) {
        const LevelConfig& level = levels[index];
        const bool unlocked = progress.isUnlocked(index);
        ImGui::PushID(index);
        ImGui::Separator();
        char label[96];
        std::snprintf(label, sizeof(label), "%d. %s", index + 1, level.name);
        ImGui::BeginDisabled(!unlocked);
        if (ImGui::Button(label, ImVec2(-1.0f, kButtonHeight))) {
            selectedLevel_ = index;
            action = MenuAction::StartLevel;
        }
        ImGui::EndDisabled();
        if (unlocked) {
            ImGui::TextWrapped("%s", level.briefing);
            const std::string grade = progress.bestGrade(index);
            if (grade.empty()) {
                ImGui::TextDisabled("Best rating: not completed");
            } else {
                ImGui::TextColored(ImVec4(0.45f, 0.85f, 1.0f, 1.0f), "Best rating: %s", grade.c_str());
            }
        } else {
            ImGui::PushStyleColor(ImGuiCol_Text, ImGui::GetStyleColorVec4(ImGuiCol_TextDisabled));
            ImGui::TextWrapped("%s", level.briefing);
            ImGui::PopStyleColor();
            ImGui::TextColored(ImVec4(1.0f, 0.65f, 0.25f, 1.0f), "LOCKED: complete the previous mission");
        }
        ImGui::PopID();
    }
    ImGui::Separator();
    ImGui::Spacing();
    if (centredButton("Back")) {
        action = MenuAction::Back;
    }
    ImGui::End();
    return action;
}

int Menu::selectedLevel() const
{
    return selectedLevel_;
}

MenuAction Menu::drawPauseMenu()
{
    MenuAction action = MenuAction::None;
    beginCentredWindow("PauseMenu", 420.0f);
    centredText("PAUSED", ImVec4(0.45f, 0.85f, 1.0f, 1.0f), 2.0f);
    ImGui::Spacing();
    if (centredButton("Resume")) {
        action = MenuAction::Resume;
    }
    if (centredButton("Restart Mission")) {
        action = MenuAction::Restart;
    }
    if (centredButton("Main Menu")) {
        action = MenuAction::MainMenu;
    }
    if (centredButton("Quit")) {
        action = MenuAction::Quit;
    }
    ImGui::Separator();
    drawControls();
    ImGui::End();
    return action;
}

MenuAction Menu::drawEndScreen(const MissionSummary& summary)
{
    MenuAction action = MenuAction::None;
    beginCentredWindow("EndScreen", 480.0f);
    if (summary.won) {
        centredText("MISSION COMPLETE", ImVec4(0.35f, 1.0f, 0.5f, 1.0f), 2.2f);
    } else {
        centredText("MISSION FAILED", ImVec4(1.0f, 0.3f, 0.25f, 1.0f), 2.2f);
    }
    if (!summary.levelName.empty()) {
        centredText(summary.levelName.c_str(), ImVec4(1.0f, 0.65f, 0.25f, 1.0f), 1.1f);
    }
    ImGui::Spacing();
    ImGui::TextWrapped("%s", summary.message.c_str());
    ImGui::Separator();
    ImGui::Text("Mission time:    %.1f s", summary.missionSeconds);
    ImGui::Text("Hull integrity:  %.0f %%", summary.hullFraction * 100.0f);
    ImGui::Text("Debris impacts:  %d", summary.impacts);
    if (summary.dockingContactSpeed >= 0.0f) {
        ImGui::Text("Docking speed:   %.2f m/s", summary.dockingContactSpeed);
    }
    if (summary.won) {
        ImGui::Text("Air remaining:   %.1f s", summary.lifeSupportLeftSeconds);
        ImGui::TextColored(ImVec4(0.45f, 0.85f, 1.0f, 1.0f), "Pilot rating:    %s", pilotGrade(summary).c_str());
    }
    ImGui::Spacing();
    if (summary.won && summary.hasNextLevel && centredButton("Next Level")) {
        action = MenuAction::NextLevel;
    }
    if (centredButton("Fly Again")) {
        action = MenuAction::Restart;
    }
    if (centredButton("Main Menu")) {
        action = MenuAction::MainMenu;
    }
    if (centredButton("Quit")) {
        action = MenuAction::Quit;
    }
    ImGui::End();
    return action;
}

void Menu::drawControls() const
{
    ImGui::TextColored(ImVec4(1.0f, 0.65f, 0.25f, 1.0f), "Flight and docking");
    ImGui::BulletText("W / S  forward thrust / brake (Shift + S  gentle reverse)");
    ImGui::BulletText("A / D  yaw,  Q / E  roll,  R / F  up / down");
    ImGui::BulletText("Mouse  pitch and yaw,  Space  brake");
    ImGui::BulletText("Shift  fine thrust,  Tab  alignment assist");
    ImGui::BulletText("V  chase / cockpit view");
    ImGui::TextColored(ImVec4(1.0f, 0.65f, 0.25f, 1.0f), "EVA");
    ImGui::BulletText("W A S D  move,  Mouse  look,  hold E  repair");
    ImGui::TextColored(ImVec4(1.0f, 0.65f, 0.25f, 1.0f), "Global");
    ImGui::BulletText("Esc  pause,  F1 / 1  debug & graphics controls");
    ImGui::BulletText("F3 / 3  stereo (VR / Anaglyph),  F11 / 5  fullscreen");
}
