#pragma once

#include "exhibitions/guided_tour.hpp"
#include "common/time_slot.hpp"

#include <string>
#include <vector>

namespace museum {

class TourSchedule {
public:
    TourSchedule() = default;
    explicit TourSchedule(std::string scheduleId);

    const std::string& scheduleId() const noexcept { return scheduleId_; }
    const std::vector<GuidedTour>& tours() const noexcept { return tours_; }

    void addTour(const GuidedTour& tour);
    std::vector<GuidedTour> findAvailableTours(const std::string& date) const;
    bool checkGuideConflict(const std::string& guideName, const TimeSlot& slot) const;
    int countToursOnDate(const std::string& date) const;

private:
    std::string scheduleId_;
    std::vector<GuidedTour> tours_;
};

} // namespace museum
