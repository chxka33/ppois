#include "exhibits/historical_period.hpp"
#include "exceptions/invalid_exhibit_data_exception.hpp"

#include <utility>

namespace museum {

namespace {
constexpr int kAncientPeriodEndYear = 500;
} // namespace

HistoricalPeriod::HistoricalPeriod(std::string name, int startYear, int endYear, std::string region)
    : name_(std::move(name)), startYear_(startYear), endYear_(endYear), region_(std::move(region)) {
    if (startYear_ > endYear_) {
        throw InvalidExhibitDataException("Historical period start year cannot exceed end year", name_);
    }
}

bool HistoricalPeriod::containsYear(int year) const {
    return year >= startYear_ && year <= endYear_;
}

int HistoricalPeriod::calculateSpanYears() const {
    return endYear_ - startYear_;
}

bool HistoricalPeriod::isAncient() const {
    return endYear_ <= kAncientPeriodEndYear;
}

} // namespace museum
