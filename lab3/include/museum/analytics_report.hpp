#pragma once

#include "common/money.hpp"
#include "visitors/visitor_feedback.hpp"

#include <string>
#include <vector>

namespace museum {

class AnalyticsReport {
public:
    AnalyticsReport() = default;
    AnalyticsReport(std::string reportId, int totalVisitors, Money ticketRevenue,
                    Money shopRevenue, Money donationsTotal);

    const std::string& reportId() const noexcept { return reportId_; }
    int totalVisitors() const noexcept { return totalVisitors_; }
    const Money& ticketRevenue() const noexcept { return ticketRevenue_; }
    const Money& shopRevenue() const noexcept { return shopRevenue_; }
    const Money& donationsTotal() const noexcept { return donationsTotal_; }
    double averageRating() const noexcept { return averageRating_; }

    Money calculateTotalIncome() const;
    void updateAverageRating(const std::vector<VisitorFeedback>& feedbacks);
    std::string generateExecutiveSummary() const;

private:
    std::string reportId_;
    int totalVisitors_ = 0;
    Money ticketRevenue_;
    Money shopRevenue_;
    Money donationsTotal_;
    double averageRating_ = 0.0;
};

} // namespace museum
