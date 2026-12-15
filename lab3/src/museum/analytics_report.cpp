#include "museum/analytics_report.hpp"

#include <sstream>
#include <utility>

namespace museum {

AnalyticsReport::AnalyticsReport(std::string reportId, int totalVisitors, Money ticketRevenue,
                                 Money shopRevenue, Money donationsTotal)
    : reportId_(std::move(reportId)),
      totalVisitors_(totalVisitors),
      ticketRevenue_(std::move(ticketRevenue)),
      shopRevenue_(std::move(shopRevenue)),
      donationsTotal_(std::move(donationsTotal)) {}

Money AnalyticsReport::calculateTotalIncome() const {
    return ticketRevenue_.add(shopRevenue_).add(donationsTotal_);
}

void AnalyticsReport::updateAverageRating(const std::vector<VisitorFeedback>& feedbacks) {
    if (feedbacks.empty()) {
        averageRating_ = 0.0;
        return;
    }
    int sum = 0;
    for (const auto& fb : feedbacks) {
        sum += fb.rating();
    }
    averageRating_ = static_cast<double>(sum) / static_cast<double>(feedbacks.size());
}

std::string AnalyticsReport::generateExecutiveSummary() const {
    std::ostringstream stream;
    stream << "Report " << reportId_ << " | Visitors: " << totalVisitors_
           << " | Total Income (RUB): " << calculateTotalIncome().convertToRub()
           << " | Avg Rating: " << averageRating_;
    return stream.str();
}

} // namespace museum
