#include "facilities/storage_vault.hpp"
#include "exceptions/exhibit_not_found_exception.hpp"
#include "exceptions/hall_capacity_exceeded_exception.hpp"

#include <algorithm>
#include <utility>

namespace museum {

StorageVault::StorageVault(std::string vaultId, int securityClearance, ClimateSensor sensor)
    : vaultId_(std::move(vaultId)), securityClearance_(securityClearance), sensor_(std::move(sensor)) {}

void StorageVault::addRack(const StorageRack& rack) {
    racks_.push_back(rack);
}

std::string StorageVault::allocateExhibit(Exhibit& exhibit) {
    for (auto& rack : racks_) {
        if (rack.canStore(exhibit)) {
            rack.storeExhibit(exhibit);
            return rack.rackId();
        }
    }
    throw HallCapacityExceededException("No storage rack has capacity for exhibit", vaultId_);
}

void StorageVault::retrieveExhibit(const std::string& exhibitId, double weightKg) {
    for (auto& rack : racks_) {
        const auto& ids = rack.storedExhibitIds();
        if (std::find(ids.begin(), ids.end(), exhibitId) != ids.end()) {
            rack.releaseExhibit(exhibitId, weightKg);
            return;
        }
    }
    throw ExhibitNotFoundException("Exhibit not found in storage vault", exhibitId);
}

bool StorageVault::auditClimate() const {
    return !sensor_.detectAnomaly();
}

} // namespace museum
