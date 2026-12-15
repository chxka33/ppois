#include "staff/security_guard.hpp"
#include "exceptions/security_breach_exception.hpp"

#include <algorithm>
#include <utility>

namespace museum {

SecurityGuard::SecurityGuard(std::string employeeId, std::string fullName, ContactInfo contact, Money monthlySalary,
                             int clearanceLevel)
    : Employee(std::move(employeeId), std::move(fullName), "SecurityGuard",
               std::move(contact), std::move(monthlySalary)),
      clearanceLevel_(clearanceLevel) {}

void SecurityGuard::assignZone(const SecurityZone& zone) {
    if (!hasClearanceFor(zone)) {
        throw SecurityBreachException("Guard clearance insufficient for zone", fullName());
    }
    if (std::find(assignedZoneIds_.begin(), assignedZoneIds_.end(), zone.zoneId()) == assignedZoneIds_.end()) {
        assignedZoneIds_.push_back(zone.zoneId());
    }
}

void SecurityGuard::respondToAlert(SecuritySystem& system, const std::string& zoneId, const std::string& note) const {
    system.recordIncident(zoneId, "Guard " + fullName() + " responded: " + note);
}

bool SecurityGuard::hasClearanceFor(const SecurityZone& zone) const {
    return zone.verifyAccess(clearanceLevel_);
}

} // namespace museum
