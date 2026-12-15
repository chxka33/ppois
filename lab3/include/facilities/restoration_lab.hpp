#pragma once

#include "exhibits/exhibit.hpp"
#include "common/money.hpp"
#include "facilities/restoration_task.hpp"

#include <string>
#include <vector>

namespace museum {

class RestorationLab {
public:
    RestorationLab() = default;
    RestorationLab(std::string labId, int maxConcurrentTasks);

    const std::string& labId() const noexcept { return labId_; }
    const std::vector<RestorationTask>& activeTasks() const noexcept { return activeTasks_; }
    const std::vector<RestorationTask>& completedTasks() const noexcept { return completedTasks_; }
    int maxConcurrentTasks() const noexcept { return maxConcurrentTasks_; }

    void submitTask(RestorationTask task, Exhibit& exhibit);
    void finishTask(const std::string& taskId, Exhibit& exhibit);
    bool hasCapacity() const;
    Money calculateTotalRestorationCost() const;

private:
    std::string labId_;
    std::vector<RestorationTask> activeTasks_;
    std::vector<RestorationTask> completedTasks_;
    int maxConcurrentTasks_ = 5;
};

} // namespace museum
