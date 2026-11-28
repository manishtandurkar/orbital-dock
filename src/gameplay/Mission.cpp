#include "gameplay/Mission.h"

#include <algorithm>

void Mission::reset()
{
    lifeSupportSeconds_ = lifeSupportCapacity_;
    missionSeconds_ = 0.0f;
    impactCount_ = 0;
    damageTaken_ = 0.0f;
    repairsDone_ = 0;
    lossReason_ = LossReason::None;
}

void Mission::updateFlight(float deltaSeconds)
{
    missionSeconds_ += deltaSeconds;
}

void Mission::startEva()
{
    lifeSupportSeconds_ = lifeSupportCapacity_;
}

void Mission::updateEva(float deltaSeconds)
{
    missionSeconds_ += deltaSeconds;
    if (!isRepaired()) {
        lifeSupportSeconds_ = std::max(lifeSupportSeconds_ - deltaSeconds, 0.0f);
    }
}

void Mission::recordImpact(float damage)
{
    ++impactCount_;
    damageTaken_ += damage;
}

void Mission::markRepaired()
{
    ++repairsDone_;
}

void Mission::setLifeSupportCapacity(float seconds)
{
    lifeSupportCapacity_ = std::max(seconds, 1.0f);
    lifeSupportSeconds_ = lifeSupportCapacity_;
}

void Mission::setRequiredRepairs(int count)
{
    repairsRequired_ = std::max(count, 1);
}

void Mission::fail(LossReason reason)
{
    lossReason_ = reason;
}

float Mission::lifeSupportSeconds() const
{
    return lifeSupportSeconds_;
}

float Mission::lifeSupportFraction() const
{
    return lifeSupportSeconds_ / lifeSupportCapacity_;
}

bool Mission::isLifeSupportDepleted() const
{
    return lifeSupportSeconds_ <= 0.0f;
}

bool Mission::isRepaired() const
{
    return repairsDone_ >= repairsRequired_;
}

int Mission::repairsDone() const
{
    return repairsDone_;
}

int Mission::repairsRequired() const
{
    return repairsRequired_;
}

LossReason Mission::lossReason() const
{
    return lossReason_;
}

std::string Mission::lossMessage() const
{
    switch (lossReason_) {
    case LossReason::HullDestroyed:
        return "Hull breach. The pod broke apart in the debris field.";
    case LossReason::LifeSupportDepleted:
        return "Life support ran out before the panel was repaired.";
    case LossReason::LeftMissionArea:
        return "The pod drifted out of the mission area and lost contact with the station.";
    case LossReason::None:
        break;
    }
    return "Mission failed.";
}

float Mission::missionSeconds() const
{
    return missionSeconds_;
}

int Mission::impactCount() const
{
    return impactCount_;
}

float Mission::damageTaken() const
{
    return damageTaken_;
}
