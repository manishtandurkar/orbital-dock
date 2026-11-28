#include "ui/SceneGraphPanel.h"

#include "render/Renderer.h"
#include "scene/SceneNode.h"

#include <glm/gtc/quaternion.hpp>
#include <imgui.h>

namespace {

constexpr size_t kChildrenShownBeforeCollapse = 12;

}

void SceneGraphPanel::draw(const SceneNode& root) const
{
    const ImVec2 display = ImGui::GetIO().DisplaySize;
    ImGui::SetNextWindowPos(ImVec2(display.x - 16.0f, display.y - 16.0f), ImGuiCond_Always, ImVec2(1.0f, 1.0f));
    ImGui::SetNextWindowSize(ImVec2(380.0f, display.y * 0.45f), ImGuiCond_Always);
    ImGui::SetNextWindowBgAlpha(0.7f);
    ImGui::Begin("Scene graph (local transforms)", nullptr,
        ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoSavedSettings | ImGuiWindowFlags_NoFocusOnAppearing);
    ImGui::TextDisabled("World = parent world x local (T * R * S)");
    drawNode(root);
    ImGui::End();
}

void SceneGraphPanel::drawNode(const SceneNode& node) const
{
    const auto& children = node.children();
    ImGuiTreeNodeFlags flags = ImGuiTreeNodeFlags_SpanAvailWidth;
    if (children.empty()) {
        flags |= ImGuiTreeNodeFlags_Leaf;
    }
    if (children.size() <= kChildrenShownBeforeCollapse && !children.empty()) {
        flags |= ImGuiTreeNodeFlags_DefaultOpen;
    }
    const bool open = ImGui::TreeNodeEx(static_cast<const void*>(&node), flags, "%s%s", node.name().c_str(),
        node.isVisible() ? "" : " (hidden)");
    if (ImGui::IsItemHovered()) {
        const glm::vec3 position = node.position();
        const glm::vec3 euler = glm::degrees(glm::eulerAngles(node.rotation()));
        const glm::vec3 scale = node.scale();
        ImGui::SetTooltip("T (%.2f, %.2f, %.2f)\nR (%.1f, %.1f, %.1f) deg\nS (%.2f, %.2f, %.2f)", position.x, position.y,
            position.z, euler.x, euler.y, euler.z, scale.x, scale.y, scale.z);
    }
    if (!open) {
        return;
    }
    const glm::vec3 euler = glm::degrees(glm::eulerAngles(node.rotation()));
    ImGui::TextDisabled("pos %.1f %.1f %.1f  rot %.0f %.0f %.0f", node.position().x, node.position().y, node.position().z,
        euler.x, euler.y, euler.z);
    for (const auto& child : children) {
        drawNode(*child);
    }
    ImGui::TreePop();
}

void SceneGraphPanel::drawGraphicsControls(RenderSettings& settings, int& stereoModeIndex) const
{
    const ImVec2 display = ImGui::GetIO().DisplaySize;
    ImGui::SetNextWindowPos(ImVec2(16.0f, display.y * 0.5f), ImGuiCond_Always, ImVec2(0.0f, 0.5f));
    ImGui::SetNextWindowBgAlpha(0.75f);
    ImGui::Begin("Graphics Pipeline (F1)", nullptr,
        ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_AlwaysAutoResize
            | ImGuiWindowFlags_NoSavedSettings | ImGuiWindowFlags_NoFocusOnAppearing);
    ImGui::TextColored(ImVec4(0.45f, 0.85f, 1.0f, 1.0f), "Live Shader & VR Controls");
    ImGui::Checkbox("Wireframe Mesh", &settings.wireframe);
    ImGui::Checkbox("Sun Shadow Map (2048 PCF)", &settings.shadowsEnabled);
    ImGui::Checkbox("HDR Bloom & Tone Map", &settings.bloomEnabled);
    ImGui::Checkbox("Sun Directional Light", &settings.sunLightEnabled);
    ImGui::Checkbox("Point Lights (Beacons/Arc)", &settings.pointLightsEnabled);
    ImGui::Separator();
    const char* stereoModes[] = {"Off", "VR Side-by-Side", "Red-Cyan Anaglyph"};
    ImGui::SetNextItemWidth(170.0f);
    ImGui::Combo("Stereo (F3)", &stereoModeIndex, stereoModes, 3);
    if (stereoModeIndex == 1) {
        ImGui::Checkbox("VR Lens Distortion", &settings.vrDistortion);
    }
    ImGui::End();
}
