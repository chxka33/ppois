#pragma once

#include "exhibits/exhibit.hpp"
#include "common/money.hpp"

#include <string>

namespace museum {

class RestorationTask {
public:
    RestorationTask() = default;
    RestorationTask(std::string taskId, std::string exhibitId, std::string restorerName,
                    std::string description, int targetConditionScore, Money cost);

    const std::string& taskId() const noexcept { return taskId_; }
    const std::string& exhibitId() const noexcept { return exhibitId_; }
    const std::string& restorerName() const noexcept { return restorerName_; }
    const std::string& description() const noexcept { return description_; }
    int targetConditionScore() const noexcept { return targetConditionScore_; }
    bool isCompleted() const noexcept { return completed_; }
    const Money& cost() const noexcept { return cost_; }

    void startTask(Exhibit& exhibit);
    void completeTask(Exhibit& exhibit);
    Money estimateBudget(double complexityFactor) const;

private:
    std::string taskId_;
    std::string exhibitId_;
    std::string restorerName_;
    std::string description_;
    int targetConditionScore_ = 9;
    bool completed_ = false;
    Money cost_;
};

} // namespace museum
