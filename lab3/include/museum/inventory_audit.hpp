#pragma once

#include "exhibits/exhibit.hpp"

#include <string>
#include <vector>

namespace museum {

class InventoryAudit {
public:
    InventoryAudit() = default;
    InventoryAudit(std::string auditId, std::string auditDate, std::string auditorName,
                   std::vector<std::string> expectedIds);

    const std::string& auditId() const noexcept { return auditId_; }
    const std::string& auditDate() const noexcept { return auditDate_; }
    const std::string& auditorName() const noexcept { return auditorName_; }
    const std::vector<std::string>& expectedIds() const noexcept { return expectedIds_; }
    const std::vector<std::string>& verifiedIds() const noexcept { return verifiedIds_; }
    const std::vector<std::string>& missingIds() const noexcept { return missingIds_; }

    void verifyExhibit(const Exhibit& exhibit);
    void finalizeAudit();
    double calculateDiscrepancyRate() const;

private:
    std::string auditId_;
    std::string auditDate_;
    std::string auditorName_;
    std::vector<std::string> expectedIds_;
    std::vector<std::string> verifiedIds_;
    std::vector<std::string> missingIds_;
};

} // namespace museum
