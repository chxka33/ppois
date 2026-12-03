#pragma once

#include "common/time_slot.hpp"
#include "visitors/visitor.hpp"

#include <string>
#include <vector>

namespace museum {

class GuidedTour {
public:
    GuidedTour() = default;
    GuidedTour(std::string tourId, std::string title, std::string guideName, TimeSlot timeSlot,
               std::string exhibitionId, int maxGroupSize);

    const std::string& tourId() const noexcept { return tourId_; }
    const std::string& title() const noexcept { return title_; }
    const std::string& guideName() const noexcept { return guideName_; }
    const TimeSlot& timeSlot() const noexcept { return timeSlot_; }
    const std::string& exhibitionId() const noexcept { return exhibitionId_; }
    int maxGroupSize() const noexcept { return maxGroupSize_; }
    const std::vector<std::string>& registeredVisitorIds() const noexcept { return registeredVisitorIds_; }

    void registerVisitor(const Visitor& visitor);
    void cancelVisitor(const std::string& visitorId);
    int availableSeats() const;
    bool isFull() const;

private:
    std::string tourId_;
    std::string title_;
    std::string guideName_;
    TimeSlot timeSlot_;
    std::string exhibitionId_;
    int maxGroupSize_ = 15;
    std::vector<std::string> registeredVisitorIds_;
};

} // namespace museum
