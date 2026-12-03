#pragma once

#include "exhibits/exhibit.hpp"

#include <string>
#include <vector>

namespace museum {

class StorageRack {
public:
    StorageRack() = default;
    StorageRack(std::string rackId, std::string zoneCode, double maxWeightKg);

    const std::string& rackId() const noexcept { return rackId_; }
    const std::string& zoneCode() const noexcept { return zoneCode_; }
    double maxWeightKg() const noexcept { return maxWeightKg_; }
    double currentWeightKg() const noexcept { return currentWeightKg_; }
    const std::vector<std::string>& storedExhibitIds() const noexcept { return storedExhibitIds_; }

    bool canStore(const Exhibit& exhibit) const;
    void storeExhibit(Exhibit& exhibit);
    void releaseExhibit(const std::string& exhibitId, double weightKg);

private:
    std::string rackId_;
    std::string zoneCode_;
    double maxWeightKg_ = 500.0;
    double currentWeightKg_ = 0.0;
    std::vector<std::string> storedExhibitIds_;
};

} // namespace museum
