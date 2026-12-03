#pragma once

#include "museum/audit_log_entry.hpp"
#include "museum/security_zone.hpp"

#include <string>
#include <vector>

namespace museum {

class SecuritySystem {
public:
    SecuritySystem() = default;
    explicit SecuritySystem(std::string systemId);

    const std::string& systemId() const noexcept { return systemId_; }
    const std::vector<SecurityZone>& zones() const noexcept { return zones_; }
    const std::vector<AuditLogEntry>& auditLog() const noexcept { return auditLog_; }
    bool isLockdownActive() const noexcept { return lockdownActive_; }

    void registerZone(const SecurityZone& zone);
    bool performAccessCheck(const std::string& zoneId, int clearanceLevel, const std::string& actorName);
    void activateLockdown(const std::string& reason);
    void liftLockdown(int adminClearance);
    void recordIncident(const std::string& zoneId, const std::string& details);

private:
    std::string systemId_;
    std::vector<SecurityZone> zones_;
    std::vector<AuditLogEntry> auditLog_;
    bool lockdownActive_ = false;
};

} // namespace museum
