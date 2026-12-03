#include "visitors/visitor_feedback.hpp"

#include <algorithm>
#include <utility>

namespace museum {

namespace {
constexpr int kMinRating = 1;
constexpr int kMaxRating = 5;
constexpr int kPositiveRatingThreshold = 4;
constexpr int kNegativeRatingThreshold = 2;
} // namespace

VisitorFeedback::VisitorFeedback(std::string feedbackId, std::string visitorId, std::string exhibitionId,
                                 int rating, std::string comment)
    : feedbackId_(std::move(feedbackId)),
      visitorId_(std::move(visitorId)),
      exhibitionId_(std::move(exhibitionId)),
      rating_(std::clamp(rating, kMinRating, kMaxRating)),
      comment_(std::move(comment)) {}

bool VisitorFeedback::isPositive() const {
    return rating_ >= kPositiveRatingThreshold;
}

bool VisitorFeedback::isNegative() const {
    return rating_ <= kNegativeRatingThreshold;
}

std::string VisitorFeedback::formatSummary() const {
    return "[" + std::to_string(rating_) + "/5] Visitor " + visitorId_ + ": " + comment_;
}

} // namespace museum
