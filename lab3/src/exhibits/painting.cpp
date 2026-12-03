#include "exhibits/painting.hpp"

#include <utility>

namespace museum {

namespace {
constexpr int kVarnishCleaningThreshold = 5;
} // namespace

Painting::Painting(std::string inventoryId, std::string title, int creationYear, Money estimatedValue,
                   Dimensions dimensions, Material material, HistoricalPeriod period, Author author,
                   ProvenanceRecord provenance, ConditionReport condition,
                   std::string medium, std::string canvasType, bool isFramed)
    : Exhibit(std::move(inventoryId), std::move(title), creationYear, std::move(estimatedValue),
              dimensions, std::move(material), std::move(period), std::move(author),
              std::move(provenance), std::move(condition)),
      medium_(std::move(medium)),
      canvasType_(std::move(canvasType)),
      isFramed_(isFramed) {}

std::string Painting::assessVarnishState() const {
    if (condition().scoreOutOf10() <= kVarnishCleaningThreshold) {
        return "Yellowed / requires cleaning";
    }
    return "Stable protective varnish";
}

bool Painting::requiresUvFilter() const {
    return medium_ == "watercolor" || medium_ == "tempera" || material().isSensitiveToHumidity();
}

void Painting::prepareFrameForTransit() {
    if (!isFramed_) {
        isFramed_ = true;
    }
}

} // namespace museum
