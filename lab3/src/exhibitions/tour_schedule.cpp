#include "exhibitions/tour_schedule.hpp"
#include "exceptions/tour_schedule_conflict_exception.hpp"

#include <utility>

namespace museum {

TourSchedule::TourSchedule(std::string scheduleId) : scheduleId_(std::move(scheduleId)) {}

void TourSchedule::addTour(const GuidedTour& tour) {
    if (checkGuideConflict(tour.guideName(), tour.timeSlot())) {
        throw TourScheduleConflictException("Guide already booked for this time slot", tour.guideName());
    }
    tours_.push_back(tour);
}

std::vector<GuidedTour> TourSchedule::findAvailableTours(const std::string& date) const {
    std::vector<GuidedTour> available;
    for (const auto& tour : tours_) {
        if (tour.timeSlot().date() == date && !tour.isFull()) {
            available.push_back(tour);
        }
    }
    return available;
}

bool TourSchedule::checkGuideConflict(const std::string& guideName, const TimeSlot& slot) const {
    for (const auto& existing : tours_) {
        if (existing.guideName() == guideName && existing.timeSlot().overlapsWith(slot)) {
            return true;
        }
    }
    return false;
}

int TourSchedule::countToursOnDate(const std::string& date) const {
    int count = 0;
    for (const auto& tour : tours_) {
        if (tour.timeSlot().date() == date) {
            ++count;
        }
    }
    return count;
}

} // namespace museum
