#include "facilities/storage_rack.hpp"
#include "exceptions/exhibit_not_found_exception.hpp"
#include "exceptions/hall_capacity_exceeded_exception.hpp"

#include <algorithm>
#include <utility>

namespace museum {

StorageRack::StorageRack(std::string rackId, std::string zoneCode, double maxWeightKg)
    : rackId_(std::move(rackId)), zoneCode_(std::move(zoneCode)), maxWeightKg_(maxWeightKg) {}

bool StorageRack::canStore(const Exhibit& exhibit) const {
    return currentWeightKg_ + exhibit.dimensions().weightKg() <= maxWeightKg_;
}

void StorageRack::storeExhibit(Exhibit& exhibit) {
    if (!canStore(exhibit)) {
        throw HallCapacityExceededException("Storage rack weight limit exceeded", rackId_);
    }
    exhibit.moveToStorage();
    currentWeightKg_ += exhibit.dimensions().weightKg();
    storedExhibitIds_.push_back(exhibit.inventoryId());
}

void StorageRack::releaseExhibit(const std::string& exhibitId, double weightKg) {
    const auto it = std::find(storedExhibitIds_.begin(), storedExhibitIds_.end(), exhibitId);
    if (it == storedExhibitIds_.end()) {
        throw ExhibitNotFoundException("Exhibit not found on storage rack", exhibitId);
    }
    storedExhibitIds_.erase(it);
    currentWeightKg_ = std::max(0.0, currentWeightKg_ - weightKg);
}

} // namespace museum
