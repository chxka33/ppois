#include "exhibits/artifact.hpp"
#include "exceptions/invalid_exhibit_data_exception.hpp"

#include <algorithm>
#include <utility>

namespace museum {

namespace {
constexpr int kMaxFragilityLevel = 5;
} // namespace

Artifact::Artifact(std::string inventoryId, std::string title, int creationYear, Money estimatedValue,
                   Dimensions dimensions, Material material, HistoricalPeriod period, Author author,
                   ProvenanceRecord provenance, ConditionReport condition,
                   std::string excavationSite, std::string culture, bool authenticityCertified)
    : Exhibit(std::move(inventoryId), std::move(title), creationYear, std::move(estimatedValue),
              dimensions, std::move(material), std::move(period), std::move(author),
              std::move(provenance), std::move(condition)),
      excavationSite_(std::move(excavationSite)),
      culture_(std::move(culture)),
      authenticityCertified_(authenticityCertified) {}

void Artifact::certifyAuthenticity(const std::string& documentRef) {
    if (documentRef.empty()) {
        throw InvalidExhibitDataException("Certification document reference cannot be empty", inventoryId());
    }
    authenticityCertified_ = true;
}

void Artifact::linkToSite(const std::string& newSite) {
    if (newSite.empty()) {
        throw InvalidExhibitDataException("Excavation site cannot be empty", inventoryId());
    }
    excavationSite_ = newSite;
}

int Artifact::assessFragility() const {
    int base = material().fragilityLevel();
    if (period().isAncient()) {
        base = std::min(kMaxFragilityLevel, base + 1);
    }
    return base;
}

} // namespace museum
