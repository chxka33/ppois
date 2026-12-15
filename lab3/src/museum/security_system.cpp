#include "museum/security_system.hpp"
#include "exceptions/security_breach_exception.hpp"

#include <utility>

namespace museum {

namespace {
constexpr int kAdminClearanceLevel = 5;
} // namespace

SecuritySystem::SecuritySystem(std::string systemId) : systemId_(std::move(systemId)) {}

void SecuritySystem::registerZone(const SecurityZone& zone) {
    zones_.push_back(zone);
}

bool SecuritySystem::performAccessCheck(const std::string& zoneId, int clearanceLevel, const std::string& actorName) {
    if (lockdownActive_) {
        auditLog_.emplace_back("NOW", actorName, "ACCESS_DENIED", "Lockdown active in " + zoneId);
        return false;
    }
    for (const auto& zone : zones_) {
        if (zone.zoneId() == zoneId) {
            const bool granted = zone.verifyAccess(clearanceLevel);
            const std::string action = granted ? "ACCESS_GRANTED" : "ACCESS_DENIED";
            auditLog_.emplace_back("NOW", actorName, action, "Zone " + zoneId);
            return granted;
        }
    }
    throw SecurityBreachException("Unknown security zone", zoneId);
}

void SecuritySystem::activateLockdown(const std::string& reason) {
    lockdownActive_ = true;
    for (auto& zone : zones_) {
        zone.armZone();
    }
    auditLog_.emplace_back("NOW", "SYSTEM", "LOCKDOWN_ACTIVATED", reason);
}

void SecuritySystem::liftLockdown(int adminClearance) {
    if (adminClearance < kAdminClearanceLevel) {
        throw SecurityBreachException("Admin clearance required to lift lockdown", systemId_);
    }
    lockdownActive_ = false;
    auditLog_.emplace_back("NOW", "ADMIN", "LOCKDOWN_LIFTED", "Normal operations resumed");
}

void SecuritySystem::recordIncident(const std::string& zoneId, const std::string& details) {
    for (auto& zone : zones_) {
        if (zone.zoneId() == zoneId) {
            zone.triggerAlarm();
            auditLog_.emplace_back("NOW", "SENSOR", "ALARM_TRIGGERED", details);
            return;
        }
    }
    throw SecurityBreachException("Cannot record incident for unknown zone", zoneId);
}

} // namespace museum
