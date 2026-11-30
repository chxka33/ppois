#pragma once

#include "employee.hpp"
#include "exhibit.hpp"
#include "exhibition.hpp"

#include <string>
#include <vector>

namespace museum {

class Curator : public Employee {
public:
    Curator() = default;
    Curator(std::string employeeId, std::string fullName, ContactInfo contact, Money monthlySalary,
            std::string specialization);

    const std::string& specialization() const noexcept { return specialization_; }
    const std::vector<std::string>& managedExhibitionIds() const noexcept { return managedExhibitionIds_; }

    void assignExhibition(const Exhibition& exhibition);
    bool approveExhibitForShow(const Exhibit& exhibit) const;
    std::string planExhibitionTheme(const std::string& title) const;

private:
    std::string specialization_;
    std::vector<std::string> managedExhibitionIds_;
};

} // namespace museum
