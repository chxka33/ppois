#include "exhibitions/exhibition.hpp"
#include "exceptions/exhibit_unavailable_exception.hpp"

#include <algorithm>
#include <utility>

namespace museum {

Exhibition::Exhibition(std::string exhibitionId, std::string title, std::string theme,
                       std::string startDate, std::string endDate)
    : exhibitionId_(std::move(exhibitionId)),
      title_(std::move(title)),
      theme_(std::move(theme)),
      startDate_(std::move(startDate)),
      endDate_(std::move(endDate)) {}

void Exhibition::assignHall(const ExhibitionHall& hall) {
    if (std::find(hallIds_.begin(), hallIds_.end(), hall.hallId()) == hallIds_.end()) {
        hallIds_.push_back(hall.hallId());
    }
}

void Exhibition::addFeaturedExhibit(const Exhibit& exhibit) {
    if (std::find(featuredExhibitIds_.begin(), featuredExhibitIds_.end(), exhibit.inventoryId()) ==
        featuredExhibitIds_.end()) {
        featuredExhibitIds_.push_back(exhibit.inventoryId());
    }
}

void Exhibition::openExhibition() {
    if (hallIds_.empty()) {
        throw ExhibitUnavailableException("Exhibition must have at least one assigned hall", exhibitionId_);
    }
    isActive_ = true;
}

void Exhibition::closeExhibition() {
    isActive_ = false;
}

bool Exhibition::isRunningOnDate(const std::string& date) const {
    return isActive_ && date >= startDate_ && date <= endDate_;
}

} // namespace museum
