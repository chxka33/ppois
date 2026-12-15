#pragma once

#include "staff/employee.hpp"
#include "common/money.hpp"
#include "common/time_slot.hpp"

#include <string>
#include <utility>
#include <vector>

namespace museum {

class StaffDirectory {
public:
    StaffDirectory() = default;
    explicit StaffDirectory(std::string directoryId);

    const std::string& directoryId() const noexcept { return directoryId_; }
    const std::vector<Employee>& employees() const noexcept { return employees_; }
    const std::vector<std::pair<std::string, TimeSlot>>& shiftAssignments() const noexcept {
        return shiftAssignments_;
    }

    void hireEmployee(const Employee& employee);
    void dismissEmployee(const std::string& employeeId);
    void assignShift(const std::string& employeeId, const TimeSlot& slot);
    Money calculateMonthlyPayroll() const;

private:
    std::string directoryId_;
    std::vector<Employee> employees_;
    std::vector<std::pair<std::string, TimeSlot>> shiftAssignments_;
};

} // namespace museum
