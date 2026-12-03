#include "staff/curator.hpp"

#include <algorithm>
#include <utility>

namespace museum {

namespace {
constexpr int kMinScoreForShow = 6;
} // namespace

Curator::Curator(std::string employeeId, std::string fullName, ContactInfo contact, Money monthlySalary,
                 std::string specialization)
    : Employee(std::move(employeeId), std::move(fullName), "Curator", std::move(contact), std::move(monthlySalary)),
      specialization_(std::move(specialization)) {}

void Curator::assignExhibition(const Exhibition& exhibition) {
    const auto& id = exhibition.exhibitionId();
    if (std::find(managedExhibitionIds_.begin(), managedExhibitionIds_.end(), id) ==
        managedExhibitionIds_.end()) {
        managedExhibitionIds_.push_back(id);
    }
}

bool Curator::approveExhibitForShow(const Exhibit& exhibit) const {
    return !exhibit.condition().needsRestoration() &&
           exhibit.condition().scoreOutOf10() >= kMinScoreForShow &&
           exhibit.status() != ExhibitStatus::OnLoan;
}

std::string Curator::planExhibitionTheme(const std::string& title) const {
    return title + " (curated in " + specialization_ + ")";
}

} // namespace museum
