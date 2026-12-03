#pragma once

#include "exhibits/exhibit.hpp"

#include <string>

namespace museum {

class Sculpture : public Exhibit {
public:
    Sculpture(std::string inventoryId, std::string title, int creationYear, Money estimatedValue,
              Dimensions dimensions, Material material, HistoricalPeriod period, Author author,
              ProvenanceRecord provenance, ConditionReport condition,
              bool pedestalRequired, bool isOutdoorCompatible, std::string carvingTechnique);

    bool pedestalRequired() const noexcept { return pedestalRequired_; }
    bool isOutdoorCompatible() const noexcept { return isOutdoorCompatible_; }
    const std::string& carvingTechnique() const noexcept { return carvingTechnique_; }

    bool checkFloorLoad(double maxFloorLoadKg) const;
    bool requiresAnchor() const;
    std::string planRigging() const;

private:
    bool pedestalRequired_ = true;
    bool isOutdoorCompatible_ = false;
    std::string carvingTechnique_;
};

} // namespace museum
