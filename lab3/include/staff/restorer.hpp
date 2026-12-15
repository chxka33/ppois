#pragma once

#include "staff/employee.hpp"
#include "exhibits/exhibit.hpp"
#include "exhibits/material.hpp"
#include "facilities/restoration_task.hpp"

#include <string>

namespace museum {

class Restorer : public Employee {
public:
    Restorer() = default;
    Restorer(std::string employeeId, std::string fullName, ContactInfo contact, Money monthlySalary,
             std::string materialSpecialty, int certificationLevel);

    const std::string& materialSpecialty() const noexcept { return materialSpecialty_; }
    int certificationLevel() const noexcept { return certificationLevel_; }
    int completedRestorations() const noexcept { return completedRestorations_; }

    bool canRestoreMaterial(const Material& material) const;
    void performRestoration(RestorationTask& task, Exhibit& exhibit);
    void recordCompletion();

private:
    std::string materialSpecialty_;
    int certificationLevel_ = 1;
    int completedRestorations_ = 0;
};

} // namespace museum
