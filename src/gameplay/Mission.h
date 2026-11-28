#pragma once

#include <string>

enum class LossReason {
    None,
    HullDestroyed,
    LifeSupportDepleted,
    LeftMissionArea
};

class Mission {
public:
    static constexpr float kLifeSupportSeconds = 120.0f;

    void reset();
    void updateFlight(float deltaSeconds);
    void startEva();
    void updateEva(float deltaSeconds);
    void recordImpact(float damage);
    void markRepaired();
    void setLifeSupportCapacity(float seconds);
    void setRequiredRepairs(int count);
    void fail(LossReason reason);

    float lifeSupportSeconds() const;
    float lifeSupportFraction() const;
    bool isLifeSupportDepleted() const;
    bool isRepaired() const;
    int repairsDone() const;
    int repairsRequired() const;
    LossReason lossReason() const;
    std::string lossMessage() const;
    float missionSeconds() const;
    int impactCount() const;
    float damageTaken() const;

private:
    float lifeSupportCapacity_ = kLifeSupportSeconds;
    float lifeSupportSeconds_ = kLifeSupportSeconds;
    float missionSeconds_ = 0.0f;
    int impactCount_ = 0;
    float damageTaken_ = 0.0f;
    int repairsDone_ = 0;
    int repairsRequired_ = 1;
    LossReason lossReason_ = LossReason::None;
};
