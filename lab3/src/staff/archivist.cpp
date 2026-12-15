#include "staff/archivist.hpp"
#include "exceptions/invalid_exhibit_data_exception.hpp"

#include <utility>

namespace museum {

Archivist::Archivist(std::string employeeId, std::string fullName, ContactInfo contact, Money monthlySalary,
                     std::string archiveSection)
    : Employee(std::move(employeeId), std::move(fullName), "Archivist", std::move(contact), std::move(monthlySalary)),
      archiveSection_(std::move(archiveSection)) {}

void Archivist::catalogExhibit(const Exhibit& exhibit) {
    if (exhibit.inventoryId().empty()) {
        throw InvalidExhibitDataException("Cannot catalog exhibit without inventory ID");
    }
    ++catalogedCount_;
}

bool Archivist::verifyProvenance(ProvenanceRecord& record, const std::string& documentRef) {
    record.markVerified(documentRef);
    return record.verifyChain();
}

std::string Archivist::logArchiveWork(const std::string& exhibitId) const {
    return "Archivist " + fullName() + " (" + archiveSection_ + ") processed " + exhibitId;
}

} // namespace museum
