#include "staff/staff_directory.hpp"
#include "exceptions/security_breach_exception.hpp"
#include "exceptions/tour_schedule_conflict_exception.hpp"

#include <utility>

namespace museum {

StaffDirectory::StaffDirectory(std::string directoryId) : directoryId_(std::move(directoryId)) {}

void StaffDirectory::hireEmployee(const Employee& employee) {
    employees_.push_back(employee);
}

void StaffDirectory::dismissEmployee(const std::string& employeeId) {
    for (auto& emp : employees_) {
        if (emp.employeeId() == employeeId) {
            emp.deactivate();
            return;
        }
    }
    throw SecurityBreachException("Employee ID not found in directory", employeeId);
}

void StaffDirectory::assignShift(const std::string& employeeId, const TimeSlot& slot) {
    for (const auto& pair : shiftAssignments_) {
        if (pair.first == employeeId && pair.second.overlapsWith(slot)) {
            throw TourScheduleConflictException("Employee shift overlaps with existing shift", employeeId);
        }
    }
    shiftAssignments_.emplace_back(employeeId, slot);
}

Money StaffDirectory::calculateMonthlyPayroll() const {
    Money total(0.0);
    for (const auto& emp : employees_) {
        if (emp.isActive()) {
            total = total.add(emp.monthlySalary());
        }
    }
    return total;
}

} // namespace museum
