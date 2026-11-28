#pragma once

#include "physics/Aabb.h"
#include "physics/Sphere.h"
#include "render/Light.h"

#include <glm/gtc/quaternion.hpp>
#include <glm/vec3.hpp>

#include <array>
#include <vector>

class ModelLibrary;
class SceneNode;

struct StationCollider {
    const SceneNode* node = nullptr;
    Aabb localBox;
    bool softCapture = false;
};

class Station {
public:
    static constexpr float kSpinDegreesPerSecond = 3.0f;
    static constexpr int kMaxRepairPanels = 3;

    Station(SceneNode& worldRoot, ModelLibrary& models);

    void reset();
    void update(float deltaSeconds, double elapsedSeconds);

    void setArmDeployed(bool deployed);
    void deployArmImmediately();
    bool isArmDeployed() const;
    void setClampsClosed(bool closed);
    bool areClampsClosed() const;
    void setAlarmActive(bool active);
    void setSpinDegreesPerSecond(float degreesPerSecond);
    void setPowerFailing(bool failing);

    void setRepairPanelCount(int count);
    int repairPanelCount() const;
    const SceneNode& repairPanel(int index) const;
    bool isPanelRepaired(int index) const;
    void setPanelRepaired(int index, bool repaired);
    bool allPanelsRepaired() const;

    SceneNode& root();
    SceneNode& dockingPort();
    SceneNode& deck();

    glm::vec3 spinAxisWorld() const;
    float spinRadiansPerSecond() const;
    glm::vec3 pointVelocity(const glm::vec3& worldPoint) const;
    glm::vec3 dockingTargetWorld() const;
    glm::vec3 dockingAxisWorld() const;
    glm::vec3 dockingUpWorld() const;
    glm::vec3 approachTargetWorld() const;
    glm::vec3 approachUpWorld() const;
    glm::mat4 dockedPodLocalTransform() const;

    const std::vector<StationCollider>& colliders() const;
    std::vector<Sphere> worldSphereColliders() const;
    void appendLights(std::vector<PointLight>& lights) const;

    float warningLightLevel() const;

private:
    struct RepairPanel {
        SceneNode* damaged = nullptr;
        SceneNode* fixed = nullptr;
        bool repaired = false;
    };

    void refreshPanelVisibility(int index);
    float floodlightPowerLevel(size_t lampIndex) const;
    void buildHierarchy(ModelLibrary& models);
    void buildColliders();
    void updateArm(float deltaSeconds);
    void holdPortSteady();
    void updateClamps(float deltaSeconds);
    void updateLights(double elapsedSeconds);

    SceneNode* root_ = nullptr;
    SceneNode* hub_ = nullptr;
    SceneNode* ring_ = nullptr;
    SceneNode* solar_ = nullptr;
    SceneNode* arm_ = nullptr;
    SceneNode* port_ = nullptr;
    SceneNode* deck_ = nullptr;
    std::array<RepairPanel, kMaxRepairPanels> repairPanels_{};
    SceneNode* warningLight_ = nullptr;
    std::array<SceneNode*, 4> clamps_{};
    std::vector<SceneNode*> floodlights_;

    std::vector<StationCollider> colliders_;
    std::vector<std::pair<const SceneNode*, Sphere>> sphereColliders_;

    float spinAngleDegrees_ = 0.0f;
    float armAngleDegrees_ = 0.0f;
    bool armDeployed_ = false;
    float clampAngleDegrees_ = 0.0f;
    bool clampsClosed_ = false;
    float spinDegreesPerSecond_ = kSpinDegreesPerSecond;
    int repairPanelCount_ = 1;
    bool powerFailing_ = false;
    double elapsedSeconds_ = 0.0;
    bool alarmActive_ = true;
    float warningLevel_ = 0.0f;
};
