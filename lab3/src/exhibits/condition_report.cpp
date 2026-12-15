#include "exhibits/condition_report.hpp"
#include "exceptions/invalid_exhibit_data_exception.hpp"

#include <algorithm>
#include <utility>

namespace museum {

namespace {
constexpr int kMinConditionScore = 1;
constexpr int kMaxConditionScore = 10;
constexpr int kCriticalConditionScore = 3;
constexpr int kRestorationThresholdScore = 5;
} // namespace

ConditionReport::ConditionReport(std::string inspectionDate, std::string inspectorName, int scoreOutOf10,
                                 std::string notes, bool needsRestoration)
    : inspectionDate_(std::move(inspectionDate)),
      inspectorName_(std::move(inspectorName)),
      scoreOutOf10_(std::clamp(scoreOutOf10, kMinConditionScore, kMaxConditionScore)),
      notes_(std::move(notes)),
      needsRestoration_(needsRestoration || scoreOutOf10_ <= kRestorationThresholdScore) {}

std::string ConditionReport::evaluateUrgency() const {
    if (scoreOutOf10_ <= kCriticalConditionScore) {
        return "CRITICAL";
    }
    if (needsRestoration_ || scoreOutOf10_ <= kRestorationThresholdScore) {
        return "HIGH";
    }
    return "NORMAL";
}

void ConditionReport::degradeScore(int delta, const std::string& reason) {
    if (delta < 0) {
        throw InvalidExhibitDataException("Degradation delta must be non-negative");
    }
    scoreOutOf10_ = std::max(kMinConditionScore, scoreOutOf10_ - delta);
    if (scoreOutOf10_ <= kRestorationThresholdScore) {
        needsRestoration_ = true;
    }
    if (!reason.empty()) {
        notes_ += "; " + reason;
    }
}

void ConditionReport::approveForDisplay(int updatedScore, const std::string& inspector) {
    scoreOutOf10_ = std::clamp(updatedScore, kMinConditionScore, kMaxConditionScore);
    inspectorName_ = inspector;
    needsRestoration_ = scoreOutOf10_ <= kRestorationThresholdScore;
}

} // namespace museum
