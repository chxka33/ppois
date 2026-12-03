#include "facilities/restoration_lab.hpp"
#include "exceptions/restoration_exception.hpp"

#include <utility>

namespace museum {

RestorationLab::RestorationLab(std::string labId, int maxConcurrentTasks)
    : labId_(std::move(labId)), maxConcurrentTasks_(maxConcurrentTasks) {}

void RestorationLab::submitTask(RestorationTask task, Exhibit& exhibit) {
    if (!hasCapacity()) {
        throw RestorationException("Restoration lab is at maximum capacity", labId_);
    }
    task.startTask(exhibit);
    activeTasks_.push_back(std::move(task));
}

void RestorationLab::finishTask(const std::string& taskId, Exhibit& exhibit) {
    for (auto it = activeTasks_.begin(); it != activeTasks_.end(); ++it) {
        if (it->taskId() == taskId) {
            it->completeTask(exhibit);
            completedTasks_.push_back(*it);
            activeTasks_.erase(it);
            return;
        }
    }
    throw RestorationException("Restoration task not found in active queue", taskId);
}

bool RestorationLab::hasCapacity() const {
    return static_cast<int>(activeTasks_.size()) < maxConcurrentTasks_;
}

Money RestorationLab::calculateTotalRestorationCost() const {
    Money total(0.0);
    for (const auto& task : activeTasks_) {
        total = total.add(task.cost());
    }
    for (const auto& task : completedTasks_) {
        total = total.add(task.cost());
    }
    return total;
}

} // namespace museum
