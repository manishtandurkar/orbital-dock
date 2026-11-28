#pragma once

#include "gameplay/Debris.h"

#include <glm/vec3.hpp>

#include <random>
#include <vector>

class ModelLibrary;
class SceneNode;

class DebrisField {
public:
    static constexpr int kDefaultPieceCount = 48;
    static constexpr int kMaxPieceCount = 96;
    static constexpr float kDefaultHunterIntervalSeconds = 15.0f;

    DebrisField(SceneNode& worldRoot, ModelLibrary& models);

    void configure(int pieceCount, float speedScale, float hunterIntervalSeconds);
    void reset();
    void update(float deltaSeconds, const glm::vec3& podPosition, const glm::vec3& podVelocity,
        const glm::vec3& podForward, bool huntersEnabled);

    std::vector<Debris>& pieces();
    const std::vector<Debris>& pieces() const;
    int countClosingOn(const glm::vec3& podPosition, const glm::vec3& podVelocity, float withinDistance) const;

private:
    float randomRange(float low, float high);
    glm::vec3 randomDirection();
    glm::vec3 randomPointInField();
    bool isOutOfBounds(const glm::vec3& position) const;
    void respawnAwayFrom(Debris& debris, const glm::vec3& podPosition);
    void launchHunter(const glm::vec3& podPosition, const glm::vec3& podVelocity, const glm::vec3& podForward);

    struct PooledNode {
        SceneNode* node;
        float modelRadius;
    };

    void rebuildPieces();
    bool huntersConfigured() const;

    SceneNode* fieldRoot_ = nullptr;
    std::vector<PooledNode> nodePool_;
    std::vector<Debris> pieces_;
    int pieceCount_ = kDefaultPieceCount;
    float speedScale_ = 1.0f;
    float hunterIntervalSeconds_ = kDefaultHunterIntervalSeconds;
    std::mt19937 random_;
    float hunterCooldown_ = 0.0f;
};
