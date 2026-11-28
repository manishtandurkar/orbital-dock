#pragma once

#include "audio/AudioEngine.h"
#include "core/DemoDirector.h"
#include "core/GameStateMachine.h"
#include "core/Input.h"
#include "core/LevelProgress.h"
#include "core/Timer.h"
#include "core/Window.h"
#include "gameplay/ChaseCamera.h"
#include "gameplay/CollisionResolver.h"
#include "gameplay/EvaController.h"
#include "gameplay/LevelConfig.h"
#include "gameplay/Mission.h"
#include "physics/DockingCheck.h"
#include "render/Camera.h"
#include "render/ModelLibrary.h"
#include "render/Renderer.h"
#include "scene/SceneNode.h"
#include "ui/DemoCaption.h"
#include "ui/Hud.h"
#include "ui/Menu.h"
#include "ui/SceneGraphPanel.h"

#include <filesystem>
#include <memory>
#include <string>

class DebrisField;
class FrameRecorder;
class ImGuiLayer;
class ParticleSystem;
class PostProcess;
class Pod;
class Station;

struct GameOptions {
    bool demo = false;
    std::filesystem::path recordDirectory;
    int startLevel = 1;
};

enum class StereoMode {
    Off = 0,
    SideBySide = 1,
    Anaglyph = 2
};

class Game {
public:
    explicit Game(const GameOptions& options = GameOptions{});
    ~Game();

    Game(const Game&) = delete;
    Game& operator=(const Game&) = delete;

    void run();

private:
    void handleGlobalInput();
    void placePodOnDockingApproach();
    void update(float deltaSeconds);
    void updateFlight(float deltaSeconds);
    void updateDocking(float deltaSeconds);
    bool isInAutoCaptureZone() const;
    void guidePodIntoPort(float deltaSeconds);
    void updateEva(float deltaSeconds);
    void updateCinematicCamera(float deltaSeconds);
    void updateAudio();
    void updateCursorCapture();
    void updateParticles(float deltaSeconds);
    void prepareDemoFrame();
    void applyDemoActions();
    void applyDemoCamera();
    void recordFrame();
    DemoSnapshot buildDemoSnapshot() const;

    void changeState(GameState next);
    void onStateEntered(GameState from, GameState to);
    void resetMission();
    void applyLevel();
    void startLevel(int index);
    const LevelConfig& level() const;
    MissionSummary buildMissionSummary() const;
    void updateTutorial(float deltaSeconds);
    std::string tutorialPrompt() const;
    void dockPod();
    void handleImpacts();
    void applyImpact(const ImpactEvent& impact);
    void explodePod();
    void showBanner(const std::string& text, float seconds);
    void applyMenuAction(MenuAction action);
    bool isPlayableState() const;

    void render();
    void renderScene();
    void renderView(const Camera& camera, const glm::ivec2& viewportOrigin, const glm::ivec2& viewportSize, const Lighting& lighting);
    void queueGuideLines();
    void renderShadows(const Lighting& lighting);
    void renderDebugVolumes();
    void renderUi();
    Lighting buildLighting() const;
    HudData buildHudData() const;
    ScreenMarker projectToScreen(const glm::vec3& worldPoint) const;

    Window window_;
    Input input_;
    Timer timer_;
    GameStateMachine stateMachine_;
    Camera camera_;
    std::unique_ptr<Renderer> renderer_;
    std::unique_ptr<ImGuiLayer> imgui_;
    std::unique_ptr<ParticleSystem> particles_;
    std::unique_ptr<PostProcess> postProcess_;
    AudioEngine audio_;
    ModelLibrary models_;
    SceneNode world_;
    std::unique_ptr<Station> station_;
    std::unique_ptr<Pod> pod_;
    std::unique_ptr<DebrisField> debris_;
    const Model* toolModel_ = nullptr;
    SceneNode* planet_ = nullptr;
    float planetSpinDegrees_ = 0.0f;

    ChaseCamera chaseCamera_;
    EvaController eva_;
    DockingCheck dockingCheck_;
    DockingStatus dockingStatus_;
    CollisionResolver collisions_;
    Mission mission_;
    Hud hud_;
    Menu menu_;
    SceneGraphPanel sceneGraphPanel_;
    std::unique_ptr<DemoDirector> demo_;
    std::unique_ptr<FrameRecorder> recorder_;
    DemoCommands demoCommands_;
    DemoCaption demoCaption_;

    LevelProgress progress_;
    int currentLevel_ = 1;
    bool showLevelSelect_ = false;
    bool tutorialThrustDone_ = false;
    float tutorialBrakeSeconds_ = 0.0f;

    bool alignmentAssist_ = true;
    bool showDebug_ = false;
    StereoMode stereoMode_ = StereoMode::Off;
    RenderSettings renderSettings_;
    bool docked_ = false;
    float dockedSeconds_ = 0.0f;
    float dockingContactSpeed_ = -1.0f;
    bool autoCaptureActive_ = false;
    float winDelaySeconds_ = -1.0f;
    float damageFlash_ = 0.0f;
    float lastLockToneStep_ = 0.0f;
    float cinematicAngle_ = 0.0f;
    float panelSparkCooldown_ = 0.0f;
    std::string banner_;
    float bannerSeconds_ = 0.0f;
    int lastPointLightCount_ = 0;
};
