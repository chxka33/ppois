#pragma once

#include "staff/employee.hpp"
#include "exhibitions/guided_tour.hpp"

#include <string>
#include <vector>

namespace museum {

class TourGuide : public Employee {
public:
    TourGuide() = default;
    TourGuide(std::string employeeId, std::string fullName, ContactInfo contact, Money monthlySalary,
              std::vector<std::string> spokenLanguages, int maxDailyTours);

    const std::vector<std::string>& spokenLanguages() const noexcept { return spokenLanguages_; }
    int maxDailyTours() const noexcept { return maxDailyTours_; }

    bool speaksLanguage(const std::string& language) const;
    bool canLeadTour(const GuidedTour& tour, int currentDailyCount) const;
    std::string formatGuideBio() const;

private:
    std::vector<std::string> spokenLanguages_;
    int maxDailyTours_ = 3;
};

} // namespace museum
