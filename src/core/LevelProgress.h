#pragma once

#include "gameplay/LevelConfig.h"

#include <array>
#include <filesystem>
#include <string>

class LevelProgress {
public:
    void load(const std::filesystem::path& file);
    void save() const;

    bool isUnlocked(int index) const;
    std::string bestGrade(int index) const;
    void recordWin(int index, const std::string& grade);

private:
    void reset();

    std::filesystem::path file_;
    int unlockedCount_ = 1;
    std::array<std::string, kLevelCount> bestGrades_;
};
