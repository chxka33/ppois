#include "common/time_slot.hpp"
#include "exceptions/tour_schedule_conflict_exception.hpp"

#include <utility>

namespace museum {

namespace {
constexpr int kMaxHourOfDay = 24;
} // namespace

TimeSlot::TimeSlot(std::string date, int startHour, int endHour)
    : date_(std::move(date)), startHour_(startHour), endHour_(endHour) {
    if (startHour_ < 0 || endHour_ > kMaxHourOfDay || startHour_ >= endHour_) {
        throw TourScheduleConflictException("Invalid time slot hours", date_);
    }
}

int TimeSlot::durationHours() const {
    return endHour_ - startHour_;
}

bool TimeSlot::overlapsWith(const TimeSlot& other) const {
    if (date_ != other.date_) {
        return false;
    }
    return startHour_ < other.endHour_ && other.startHour_ < endHour_;
}

bool TimeSlot::containsHour(int hour) const {
    return hour >= startHour_ && hour < endHour_;
}

} // namespace museum
