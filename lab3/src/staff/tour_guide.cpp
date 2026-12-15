#include "staff/tour_guide.hpp"

#include <algorithm>
#include <utility>

namespace museum {

TourGuide::TourGuide(std::string employeeId, std::string fullName, ContactInfo contact, Money monthlySalary,
                     std::vector<std::string> spokenLanguages, int maxDailyTours)
    : Employee(std::move(employeeId), std::move(fullName), "TourGuide", std::move(contact), std::move(monthlySalary)),
      spokenLanguages_(std::move(spokenLanguages)),
      maxDailyTours_(maxDailyTours) {}

bool TourGuide::speaksLanguage(const std::string& language) const {
    return std::find(spokenLanguages_.begin(), spokenLanguages_.end(), language) != spokenLanguages_.end();
}

bool TourGuide::canLeadTour(const GuidedTour& tour, int currentDailyCount) const {
    return isActive() && currentDailyCount < maxDailyTours_ && !tour.isFull();
}

std::string TourGuide::formatGuideBio() const {
    return fullName() + " | Languages: " + std::to_string(spokenLanguages_.size());
}

} // namespace museum
