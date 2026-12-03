#include "staff/employee.hpp"

#include <utility>

namespace museum {

namespace {
constexpr int kMonthsPerYear = 12;
} // namespace

Employee::Employee(std::string employeeId, std::string fullName, std::string role,
                   ContactInfo contact, Money monthlySalary)
    : employeeId_(std::move(employeeId)),
      fullName_(std::move(fullName)),
      role_(std::move(role)),
      contact_(std::move(contact)),
      monthlySalary_(std::move(monthlySalary)) {}

Money Employee::calculateAnnualSalary() const {
    return Money(monthlySalary_.amount() * kMonthsPerYear, monthlySalary_.currency(),
                 monthlySalary_.exchangeRateToRub());
}

void Employee::updateSalary(const Money& newSalary) {
    monthlySalary_ = newSalary;
}

void Employee::deactivate() {
    active_ = false;
}

std::string Employee::formatBadge() const {
    return "[" + employeeId_ + "] " + fullName_ + " - " + role_;
}

} // namespace museum
