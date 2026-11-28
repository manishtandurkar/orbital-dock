#include "core/LevelProgress.h"

#include <algorithm>
#include <fstream>
#include <sstream>

namespace {

int gradeRank(const std::string& grade)
{
    if (grade == "S") {
        return 4;
    }
    if (grade == "A") {
        return 3;
    }
    if (grade == "B") {
        return 2;
    }
    if (grade == "C") {
        return 1;
    }
    return 0;
}

bool isValidIndex(int index)
{
    return index >= 0 && index < kLevelCount;
}

}

void LevelProgress::load(const std::filesystem::path& file)
{
    file_ = file;
    reset();
    std::ifstream input(file_);
    if (!input) {
        return;
    }
    std::string line;
    while (std::getline(input, line)) {
        std::istringstream fields(line);
        std::string key;
        if (!(fields >> key)) {
            continue;
        }
        if (key == "unlocked") {
            int count = 0;
            if (!(fields >> count)) {
                reset();
                return;
            }
            unlockedCount_ = std::clamp(count, 1, kLevelCount);
        } else if (key == "grade") {
            int index = -1;
            std::string grade;
            if (!(fields >> index >> grade) || !isValidIndex(index) || gradeRank(grade) == 0) {
                reset();
                return;
            }
            bestGrades_[index] = grade;
        } else {
            reset();
            return;
        }
    }
}

void LevelProgress::save() const
{
    if (file_.empty()) {
        return;
    }
    std::ofstream output(file_, std::ios::trunc);
    if (!output) {
        return;
    }
    output << "unlocked " << unlockedCount_ << '\n';
    for (int index = 0; index < kLevelCount; ++index) {
        if (!bestGrades_[index].empty()) {
            output << "grade " << index << ' ' << bestGrades_[index] << '\n';
        }
    }
}

bool LevelProgress::isUnlocked(int index) const
{
    return isValidIndex(index) && index < unlockedCount_;
}

std::string LevelProgress::bestGrade(int index) const
{
    if (!isValidIndex(index)) {
        return "";
    }
    return bestGrades_[index];
}

void LevelProgress::recordWin(int index, const std::string& grade)
{
    if (!isValidIndex(index)) {
        return;
    }
    unlockedCount_ = std::clamp(std::max(unlockedCount_, index + 2), 1, kLevelCount);
    if (gradeRank(grade) > gradeRank(bestGrades_[index])) {
        bestGrades_[index] = grade;
    }
    save();
}

void LevelProgress::reset()
{
    unlockedCount_ = 1;
    for (std::string& grade : bestGrades_) {
        grade.clear();
    }
}
