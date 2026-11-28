#pragma once

#include "core/LevelProgress.h"

#include <string>

enum class MenuAction {
    None,
    Start,
    LevelSelect,
    StartLevel,
    NextLevel,
    Back,
    Resume,
    Restart,
    MainMenu,
    Quit
};

struct MissionSummary {
    bool won = false;
    std::string message;
    std::string levelName;
    bool hasNextLevel = false;
    float missionSeconds = 0.0f;
    float hullFraction = 0.0f;
    int impacts = 0;
    float lifeSupportLeftSeconds = 0.0f;
    float dockingContactSpeed = -1.0f;
};

std::string pilotGrade(const MissionSummary& summary);

class Menu {
public:
    MenuAction drawMainMenu(bool audioAvailable);
    MenuAction drawLevelSelect(const LevelProgress& progress);
    MenuAction drawPauseMenu();
    MenuAction drawEndScreen(const MissionSummary& summary);

    int selectedLevel() const;

private:
    void drawControls() const;

    bool showControls_ = false;
    int selectedLevel_ = 0;
};
