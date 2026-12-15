#include "facilities/restoration_task.hpp"
#include "exceptions/restoration_exception.hpp"

#include <utility>

namespace museum {

RestorationTask::RestorationTask(std::string taskId, std::string exhibitId, std::string restorerName,
                                 std::string description, int targetConditionScore, Money cost)
    : taskId_(std::move(taskId)),
      exhibitId_(std::move(exhibitId)),
      restorerName_(std::move(restorerName)),
      description_(std::move(description)),
      targetConditionScore_(targetConditionScore),
      cost_(std::move(cost)) {}

void RestorationTask::startTask(Exhibit& exhibit) {
    if (exhibit.inventoryId() != exhibitId_) {
        throw RestorationException("Exhibit ID mismatch for restoration task", taskId_);
    }
    exhibit.sendToRestoration();
}

void RestorationTask::completeTask(Exhibit& exhibit) {
    if (exhibit.inventoryId() != exhibitId_) {
        throw RestorationException("Exhibit ID mismatch when completing restoration", taskId_);
    }
    ConditionReport updated("TODAY", restorerName_, targetConditionScore_, description_, false);
    exhibit.updateCondition(updated);
    exhibit.moveToStorage();
    completed_ = true;
}

Money RestorationTask::estimateBudget(double complexityFactor) const {
    if (complexityFactor <= 0.0) {
        throw RestorationException("Complexity factor must be positive", taskId_);
    }
    return Money(cost_.amount() * complexityFactor, cost_.currency(), cost_.exchangeRateToRub());
}

} // namespace museum
