#include "facilities/exhibition_hall.hpp"
#include "exceptions/climate_violation_exception.hpp"
#include "exceptions/exhibit_not_found_exception.hpp"
#include "exceptions/hall_capacity_exceeded_exception.hpp"

#include <algorithm>
#include <utility>

namespace museum {

ExhibitionHall::ExhibitionHall(std::string hallId, std::string name, int floorNumber, int maxCapacity,
                               ClimateSensor sensor)
    : hallId_(std::move(hallId)),
      name_(std::move(name)),
      floorNumber_(floorNumber),
      maxCapacity_(maxCapacity),
      sensor_(std::move(sensor)) {}

void ExhibitionHall::addDisplayCase(const DisplayCase& displayCase) {
    displayCases_.push_back(displayCase);
}

void ExhibitionHall::addExhibit(Exhibit& exhibit) {
    if (!hasAvailableSpace()) {
        throw HallCapacityExceededException("Exhibition hall is at full capacity", hallId_);
    }
    if (!checkClimateCompliance()) {
        throw ClimateViolationException("Hall climate is out of compliance", hallId_);
    }
    exhibit.assignToDisplay();
    currentExhibitIds_.push_back(exhibit.inventoryId());
}

void ExhibitionHall::removeExhibit(const std::string& exhibitId) {
    const auto it = std::find(currentExhibitIds_.begin(), currentExhibitIds_.end(), exhibitId);
    if (it == currentExhibitIds_.end()) {
        throw ExhibitNotFoundException("Exhibit is not in this hall", exhibitId);
    }
    currentExhibitIds_.erase(it);
}

bool ExhibitionHall::checkClimateCompliance() const {
    return !sensor_.detectAnomaly();
}

bool ExhibitionHall::hasAvailableSpace() const {
    return static_cast<int>(currentExhibitIds_.size()) < maxCapacity_;
}

} // namespace museum
