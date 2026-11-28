#pragma once

#include <array>

struct LevelConfig {
    const char* name = "";
    const char* briefing = "";
    int debrisCount = 48;
    float debrisSpeedScale = 1.0f;
    float hunterIntervalSeconds = 15.0f;
    float stationSpinDegreesPerSecond = 3.0f;
    bool autoCapture = true;
    float autoCaptureDistance = 35.0f;
    float lifeSupportSeconds = 120.0f;
    int repairPanelCount = 1;
    bool nightSide = false;
    bool fuelLimited = false;
    float fuelCapacitySeconds = 0.0f;
    bool tutorial = false;
};

constexpr int kLevelCount = 5;

inline const std::array<LevelConfig, kLevelCount>& allLevels()
{
    static const std::array<LevelConfig, kLevelCount> levels = {{
        {"Training Run",
            "Learn to fly. Light debris, a still station and the docking computer will guide you in.",
            16, 0.6f, 0.0f, 0.0f, true, 45.0f, 180.0f, 1, false, false, 0.0f, true},
        {"Routine Repair",
            "A hull panel on Station Kepler-7 is failing. Fly in, dock and fix it before the air runs out.",
            48, 1.0f, 15.0f, 3.0f, true, 35.0f, 120.0f, 1, false, false, 0.0f, false},
        {"Debris Storm",
            "A collision upstream has filled the orbit with fast debris. The docking computer only helps in the last 15 m.",
            96, 1.6f, 6.0f, 3.0f, true, 15.0f, 120.0f, 2, false, false, 0.0f, false},
        {"Night Side",
            "The station is in Earth's shadow and its power is failing. Only floodlights and beacons light the way.",
            48, 1.0f, 12.0f, 3.0f, true, 35.0f, 120.0f, 2, true, false, 0.0f, false},
        {"Manual Dock",
            "The docking computer is offline and fuel is limited. Dock by hand and repair three panels.",
            64, 1.2f, 10.0f, 6.0f, false, 0.0f, 90.0f, 3, false, true, 60.0f, false},
    }};
    return levels;
}
