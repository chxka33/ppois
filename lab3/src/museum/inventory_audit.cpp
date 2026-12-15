#include "museum/inventory_audit.hpp"

#include <algorithm>
#include <utility>

namespace museum {

namespace {
constexpr double kPercentScale = 100.0;
} // namespace

InventoryAudit::InventoryAudit(std::string auditId, std::string auditDate, std::string auditorName,
                               std::vector<std::string> expectedIds)
    : auditId_(std::move(auditId)),
      auditDate_(std::move(auditDate)),
      auditorName_(std::move(auditorName)),
      expectedIds_(std::move(expectedIds)) {}

void InventoryAudit::verifyExhibit(const Exhibit& exhibit) {
    const std::string& id = exhibit.inventoryId();
    if (std::find(verifiedIds_.begin(), verifiedIds_.end(), id) == verifiedIds_.end()) {
        verifiedIds_.push_back(id);
    }
}

void InventoryAudit::finalizeAudit() {
    missingIds_.clear();
    for (const auto& expected : expectedIds_) {
        if (std::find(verifiedIds_.begin(), verifiedIds_.end(), expected) == verifiedIds_.end()) {
            missingIds_.push_back(expected);
        }
    }
}

double InventoryAudit::calculateDiscrepancyRate() const {
    if (expectedIds_.empty()) {
        return 0.0;
    }
    return (static_cast<double>(missingIds_.size()) / static_cast<double>(expectedIds_.size())) * kPercentScale;
}

} // namespace museum
