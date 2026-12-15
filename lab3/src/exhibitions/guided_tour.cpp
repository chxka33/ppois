#include "exhibitions/guided_tour.hpp"
#include "exceptions/tour_schedule_conflict_exception.hpp"
#include "exceptions/visitor_not_found_exception.hpp"

#include <algorithm>
#include <utility>

namespace museum {

GuidedTour::GuidedTour(std::string tourId, std::string title, std::string guideName, TimeSlot timeSlot,
                       std::string exhibitionId, int maxGroupSize)
    : tourId_(std::move(tourId)),
      title_(std::move(title)),
      guideName_(std::move(guideName)),
      timeSlot_(std::move(timeSlot)),
      exhibitionId_(std::move(exhibitionId)),
      maxGroupSize_(maxGroupSize) {}

void GuidedTour::registerVisitor(const Visitor& visitor) {
    if (isFull()) {
        throw TourScheduleConflictException("Guided tour has reached maximum group size", tourId_);
    }
    const auto& id = visitor.visitorId();
    if (std::find(registeredVisitorIds_.begin(), registeredVisitorIds_.end(), id) == registeredVisitorIds_.end()) {
        registeredVisitorIds_.push_back(id);
    }
}

void GuidedTour::cancelVisitor(const std::string& visitorId) {
    const auto it = std::find(registeredVisitorIds_.begin(), registeredVisitorIds_.end(), visitorId);
    if (it == registeredVisitorIds_.end()) {
        throw VisitorNotFoundException("Visitor is not registered for this tour", visitorId);
    }
    registeredVisitorIds_.erase(it);
}

int GuidedTour::availableSeats() const {
    return std::max(0, maxGroupSize_ - static_cast<int>(registeredVisitorIds_.size()));
}

bool GuidedTour::isFull() const {
    return static_cast<int>(registeredVisitorIds_.size()) >= maxGroupSize_;
}

} // namespace museum
