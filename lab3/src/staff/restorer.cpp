#include "staff/restorer.hpp"
#include "exceptions/restoration_exception.hpp"

#include <utility>

namespace museum {

namespace {
constexpr int kMinCertForFragile = 3;
} // namespace

Restorer::Restorer(std::string employeeId, std::string fullName, ContactInfo contact, Money monthlySalary,
                   std::string materialSpecialty, int certificationLevel)
    : Employee(std::move(employeeId), std::move(fullName), "Restorer", std::move(contact), std::move(monthlySalary)),
      materialSpecialty_(std::move(materialSpecialty)),
      certificationLevel_(certificationLevel) {}

bool Restorer::canRestoreMaterial(const Material& material) const {
    if (material.requiresSpecialHandling() && certificationLevel_ < kMinCertForFragile) {
        return false;
    }
    return materialSpecialty_ == "Universal" || materialSpecialty_ == material.name();
}

void Restorer::performRestoration(RestorationTask& task, Exhibit& exhibit) {
    if (!canRestoreMaterial(exhibit.material())) {
        throw RestorationException("Restorer lacks qualification for this material", fullName());
    }
    task.startTask(exhibit);
    task.completeTask(exhibit);
    recordCompletion();
}

void Restorer::recordCompletion() {
    ++completedRestorations_;
}

} // namespace museum
