#pragma once

#include <string>

namespace museum {

class TimeSlot {
public:
    TimeSlot() = default;
    TimeSlot(std::string date, int startHour, int endHour);

    const std::string& date() const noexcept { return date_; }
    int startHour() const noexcept { return startHour_; }
    int endHour() const noexcept { return endHour_; }

    int durationHours() const;
    bool overlapsWith(const TimeSlot& other) const;
    bool containsHour(int hour) const;

private:
    std::string date_;
    int startHour_ = 0;
    int endHour_ = 0;
};

} // namespace museum
