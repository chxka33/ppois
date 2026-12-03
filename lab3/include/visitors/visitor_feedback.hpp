#pragma once

#include <string>

namespace museum {

class VisitorFeedback {
public:
    VisitorFeedback() = default;
    VisitorFeedback(std::string feedbackId, std::string visitorId, std::string exhibitionId,
                    int rating, std::string comment);

    const std::string& feedbackId() const noexcept { return feedbackId_; }
    const std::string& visitorId() const noexcept { return visitorId_; }
    const std::string& exhibitionId() const noexcept { return exhibitionId_; }
    int rating() const noexcept { return rating_; }
    const std::string& comment() const noexcept { return comment_; }

    bool isPositive() const;
    bool isNegative() const;
    std::string formatSummary() const;

private:
    std::string feedbackId_;
    std::string visitorId_;
    std::string exhibitionId_;
    int rating_ = 5;
    std::string comment_;
};

} // namespace museum
