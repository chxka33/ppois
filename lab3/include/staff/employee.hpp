#pragma once

#include "common/contact_info.hpp"
#include "common/money.hpp"

#include <string>

namespace museum {

class Employee {
public:
    Employee() = default;
    Employee(std::string employeeId, std::string fullName, std::string role,
             ContactInfo contact, Money monthlySalary);
    virtual ~Employee() = default;

    const std::string& employeeId() const noexcept { return employeeId_; }
    const std::string& fullName() const noexcept { return fullName_; }
    const std::string& role() const noexcept { return role_; }
    const ContactInfo& contact() const noexcept { return contact_; }
    const Money& monthlySalary() const noexcept { return monthlySalary_; }
    bool isActive() const noexcept { return active_; }

    Money calculateAnnualSalary() const;
    void updateSalary(const Money& newSalary);
    void deactivate();
    std::string formatBadge() const;

private:
    std::string employeeId_;
    std::string fullName_;
    std::string role_;
    ContactInfo contact_;
    Money monthlySalary_;
    bool active_ = true;
};

} // namespace museum
