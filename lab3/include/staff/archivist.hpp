#pragma once

#include "staff/employee.hpp"
#include "exhibits/exhibit.hpp"
#include "exhibits/provenance_record.hpp"

#include <string>

namespace museum {

class Archivist : public Employee {
public:
    Archivist() = default;
    Archivist(std::string employeeId, std::string fullName, ContactInfo contact, Money monthlySalary,
              std::string archiveSection);

    int catalogedCount() const noexcept { return catalogedCount_; }
    const std::string& archiveSection() const noexcept { return archiveSection_; }

    void catalogExhibit(const Exhibit& exhibit);
    bool verifyProvenance(ProvenanceRecord& record, const std::string& documentRef);
    std::string logArchiveWork(const std::string& exhibitId) const;

private:
    int catalogedCount_ = 0;
    std::string archiveSection_;
};

} // namespace museum
