#pragma once

#include <string>

namespace museum {

class HistoricalPeriod {
public:
    HistoricalPeriod() = default;
    HistoricalPeriod(std::string name, int startYear, int endYear, std::string region);

    const std::string& name() const noexcept { return name_; }
    int startYear() const noexcept { return startYear_; }
    int endYear() const noexcept { return endYear_; }
    const std::string& region() const noexcept { return region_; }

    bool containsYear(int year) const;
    int calculateSpanYears() const;
    bool isAncient() const;

private:
    std::string name_;
    int startYear_ = 0;
    int endYear_ = 0;
    std::string region_;
};

} // namespace museum
