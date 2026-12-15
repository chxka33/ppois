#pragma once

#include "staff/employee.hpp"
#include "museum/security_system.hpp"
#include "museum/security_zone.hpp"

#include <string>
#include <vector>

namespace museum {

class SecurityGuard : public Employee {
public:
    SecurityGuard() = default;
    SecurityGuard(std::string employeeId, std::string fullName, ContactInfo contact, Money monthlySalary,
                  int clearanceLevel);

    int clearanceLevel() const noexcept { return clearanceLevel_; }
    const std::vector<std::string>& assignedZoneIds() const noexcept { return assignedZoneIds_; }

    void assignZone(const SecurityZone& zone);
    void respondToAlert(SecuritySystem& system, const std::string& zoneId, const std::string& note) const;
    bool hasClearanceFor(const SecurityZone& zone) const;

private:
    int clearanceLevel_ = 1;
    std::vector<std::string> assignedZoneIds_;
};

} // namespace museum
