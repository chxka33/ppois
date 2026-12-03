#pragma once

#include "facilities/climate_sensor.hpp"
#include "exhibits/exhibit.hpp"
#include "facilities/storage_rack.hpp"

#include <string>
#include <vector>

namespace museum {

class StorageVault {
public:
    StorageVault() = default;
    StorageVault(std::string vaultId, int securityClearance, ClimateSensor sensor);

    const std::string& vaultId() const noexcept { return vaultId_; }
    int securityClearance() const noexcept { return securityClearance_; }
    const std::vector<StorageRack>& racks() const noexcept { return racks_; }
    const ClimateSensor& sensor() const noexcept { return sensor_; }

    void addRack(const StorageRack& rack);
    std::string allocateExhibit(Exhibit& exhibit);
    void retrieveExhibit(const std::string& exhibitId, double weightKg);
    bool auditClimate() const;

private:
    std::string vaultId_;
    int securityClearance_ = 3;
    std::vector<StorageRack> racks_;
    ClimateSensor sensor_;
};

} // namespace museum
