#include "exhibits/sculpture.hpp"

#include <utility>

namespace museum {

namespace {
constexpr double kHeavySculptureWeightKg = 200.0;
constexpr double kTallSculptureHeightCm = 150.0;
} // namespace

Sculpture::Sculpture(std::string inventoryId, std::string title, int creationYear, Money estimatedValue,
                     Dimensions dimensions, Material material, HistoricalPeriod period, Author author,
                     ProvenanceRecord provenance, ConditionReport condition,
                     bool pedestalRequired, bool isOutdoorCompatible, std::string carvingTechnique)
    : Exhibit(std::move(inventoryId), std::move(title), creationYear, std::move(estimatedValue),
              dimensions, std::move(material), std::move(period), std::move(author),
              std::move(provenance), std::move(condition)),
      pedestalRequired_(pedestalRequired),
      isOutdoorCompatible_(isOutdoorCompatible),
      carvingTechnique_(std::move(carvingTechnique)) {}

bool Sculpture::checkFloorLoad(double maxFloorLoadKg) const {
    return dimensions().weightKg() <= maxFloorLoadKg;
}

bool Sculpture::requiresAnchor() const {
    return dimensions().heightCm() >= kTallSculptureHeightCm ||
           dimensions().weightKg() >= kHeavySculptureWeightKg;
}

std::string Sculpture::planRigging() const {
    if (dimensions().isOversized() || requiresAnchor()) {
        return "Crane + reinforced anchor rigging";
    }
    return "Standard two-person padded lift";
}

} // namespace museum
