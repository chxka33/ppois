#include "facilities/display_case.hpp"
#include "exceptions/hall_capacity_exceeded_exception.hpp"

#include <utility>

namespace museum {

DisplayCase::DisplayCase(std::string caseId, bool hasUvGlass, bool isClimateSealed, Dimensions maxDimensions)
    : caseId_(std::move(caseId)),
      hasUvGlass_(hasUvGlass),
      isClimateSealed_(isClimateSealed),
      maxDimensions_(maxDimensions) {}

bool DisplayCase::canFitExhibit(const Exhibit& exhibit) const {
    if (!occupiedByExhibitId_.empty()) {
        return false;
    }
    return exhibit.dimensions().fitsInBox(maxDimensions_);
}

void DisplayCase::placeExhibit(const Exhibit& exhibit) {
    if (!canFitExhibit(exhibit)) {
        throw HallCapacityExceededException("Exhibit does not fit or display case is occupied", caseId_);
    }
    occupiedByExhibitId_ = exhibit.inventoryId();
}

void DisplayCase::clearCase() {
    occupiedByExhibitId_.clear();
}

} // namespace museum
