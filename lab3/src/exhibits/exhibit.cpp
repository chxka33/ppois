#include "exhibits/exhibit.hpp"
#include "exceptions/exhibit_unavailable_exception.hpp"
#include "exceptions/invalid_exhibit_data_exception.hpp"

#include <utility>

namespace museum {

namespace {
constexpr int kLoanMinConditionScore = 7;
constexpr double kInsuranceMultiplier = 1.25;
} // namespace

Exhibit::Exhibit(std::string inventoryId, std::string title, int creationYear, Money estimatedValue,
                 Dimensions dimensions, Material material, HistoricalPeriod period, Author author,
                 ProvenanceRecord provenance, ConditionReport condition)
    : inventoryId_(std::move(inventoryId)),
      title_(std::move(title)),
      creationYear_(creationYear),
      estimatedValue_(std::move(estimatedValue)),
      dimensions_(dimensions),
      material_(std::move(material)),
      period_(std::move(period)),
      author_(std::move(author)),
      provenance_(std::move(provenance)),
      condition_(std::move(condition)) {
    if (inventoryId_.empty() || title_.empty()) {
        throw InvalidExhibitDataException("Exhibit must have non-empty inventory ID and title");
    }
}

void Exhibit::assignToDisplay() {
    if (condition_.needsRestoration()) {
        throw ExhibitUnavailableException("Cannot display exhibit needing restoration", inventoryId_);
    }
    if (status_ == ExhibitStatus::OnLoan) {
        throw ExhibitUnavailableException("Exhibit is currently on loan", inventoryId_);
    }
    status_ = ExhibitStatus::OnDisplay;
}

void Exhibit::moveToStorage() {
    if (status_ == ExhibitStatus::OnLoan) {
        throw ExhibitUnavailableException("Cannot move loaned exhibit to storage directly", inventoryId_);
    }
    status_ = ExhibitStatus::InStorage;
}

void Exhibit::sendToRestoration() {
    if (status_ == ExhibitStatus::OnLoan) {
        throw ExhibitUnavailableException("Cannot restore exhibit while on loan", inventoryId_);
    }
    status_ = ExhibitStatus::InRestoration;
}

void Exhibit::markOnLoan() {
    if (!isEligibleForLoan()) {
        throw ExhibitUnavailableException("Exhibit is not eligible for loan", inventoryId_);
    }
    status_ = ExhibitStatus::OnLoan;
}

void Exhibit::updateCondition(const ConditionReport& report) {
    condition_ = report;
    if (condition_.needsRestoration() && status_ == ExhibitStatus::OnDisplay) {
        status_ = ExhibitStatus::InStorage;
    }
}

Money Exhibit::calculateInsuranceValue() const {
    return Money(estimatedValue_.amount() * kInsuranceMultiplier, estimatedValue_.currency(),
                 estimatedValue_.exchangeRateToRub());
}

bool Exhibit::isEligibleForLoan() const {
    const bool statusOk = (status_ == ExhibitStatus::InStorage || status_ == ExhibitStatus::OnDisplay);
    return statusOk && !condition_.needsRestoration() &&
           condition_.scoreOutOf10() >= kLoanMinConditionScore && provenance_.verifyChain();
}

} // namespace museum
