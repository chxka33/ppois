#include "museum/security_zone.hpp"
#include "exceptions/security_breach_exception.hpp"

#include <utility>

namespace museum {

SecurityZone::SecurityZone(std::string zoneId, std::string name, int accessLevel)
    : zoneId_(std::move(zoneId)), name_(std::move(name)), accessLevel_(accessLevel) {}

void SecurityZone::armZone() {
    alarmArmed_ = true;
}

void SecurityZone::disarmZone(int clearanceLevel) {
    if (!verifyAccess(clearanceLevel)) {
        throw SecurityBreachException("Insufficient clearance to disarm zone", zoneId_);
    }
    alarmArmed_ = false;
}

void SecurityZone::triggerAlarm() {
    alarmArmed_ = true;
    ++incidentCount_;
}

bool SecurityZone::verifyAccess(int clearanceLevel) const {
    return clearanceLevel >= accessLevel_;
}

} // namespace museum
