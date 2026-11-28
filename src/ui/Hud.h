#pragma once

#include "core/GameStateMachine.h"
#include "physics/DockingCheck.h"

#include <glm/vec2.hpp>

#include <string>
#include <vector>

struct ScreenMarker {
    bool visible = false;
    glm::vec2 position{0.0f};
};

struct RadarBlip {
    glm::vec2 offset{0.0f};
    bool isStation = false;
    bool isClosing = false;
};

struct HudData {
    GameState state = GameState::Flight;
    float hullFraction = 1.0f;
    float speed = 0.0f;
    float distanceToPort = 0.0f;
    int closingDebris = 0;
    float damageFlash = 0.0f;
    bool alignmentAssist = true;
    bool cockpitView = false;
    DockingStatus docking;
    DockingTolerance tolerance;
    bool docked = false;
    ScreenMarker portMarker;
    ScreenMarker boresightMarker;
    ScreenMarker navigationMarker;
    bool navigationArrowVisible = false;
    glm::vec2 navigationArrowDirection{0.0f, -1.0f};
    float distanceToApproachGate = 0.0f;
    bool precisionThrust = false;
    bool stereo = false;
    std::string stereoLabel = "Off";
    bool paused = false;
    bool leavingMissionArea = false;
    float lifeSupportSeconds = 0.0f;
    float lifeSupportFraction = 1.0f;
    bool canInteract = false;
    bool repairing = false;
    float repairProgress = 0.0f;
    float distanceToPanel = 0.0f;
    std::string banner;
    float bannerAlpha = 0.0f;
    bool showDebug = false;
    float framesPerSecond = 0.0f;
    int pointLightCount = 0;
    std::vector<RadarBlip> radarBlips;
    bool fuelLimited = false;
    float fuelFraction = 1.0f;
    bool outOfFuel = false;
    float safeSpeed = 2.0f;
    bool showBrakeHint = false;
    std::string tutorialText;
    std::string levelName;
    int repairsDone = 0;
    int repairsRequired = 1;
    bool autoCaptureAvailable = true;
};

class Hud {
public:
    void draw(const HudData& data) const;

private:
    void drawFlightPanel(const HudData& data) const;
    void drawDockingPanel(const HudData& data) const;
    void drawDockingMarkers(const HudData& data) const;
    void drawNavigation(const HudData& data) const;
    void drawRadar(const HudData& data) const;
    void drawEvaPanel(const HudData& data) const;
    void drawDamageFlash(const HudData& data) const;
    void drawBanner(const HudData& data) const;
    void drawBrakeHint(const HudData& data) const;
    void drawTutorial(const HudData& data) const;
    void drawDebug(const HudData& data) const;
};
