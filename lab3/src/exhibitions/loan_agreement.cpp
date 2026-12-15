#include "exhibitions/loan_agreement.hpp"
#include "exceptions/loan_agreement_exception.hpp"

#include <utility>

namespace museum {

LoanAgreement::LoanAgreement(std::string agreementId, std::string exhibitId, PartnerMuseum partner, bool isOutgoing,
                             std::string startDate, std::string endDate, Money insuredAmount)
    : agreementId_(std::move(agreementId)),
      exhibitId_(std::move(exhibitId)),
      partner_(std::move(partner)),
      isOutgoing_(isOutgoing),
      startDate_(std::move(startDate)),
      endDate_(std::move(endDate)),
      insuredAmount_(std::move(insuredAmount)) {}

void LoanAgreement::approveAgreement(Exhibit& exhibit) {
    if (!partner_.isTrustedPartner()) {
        throw LoanAgreementException("Partner museum trust rating is too low", partner_.name());
    }
    if (!verifyInsuranceCoverage(exhibit)) {
        throw LoanAgreementException("Insufficient insurance coverage for loan", agreementId_);
    }
    if (isOutgoing_) {
        exhibit.markOnLoan();
    }
    approved_ = true;
}

bool LoanAgreement::verifyInsuranceCoverage(const Exhibit& exhibit) const {
    return insuredAmount_.convertToRub() >= exhibit.calculateInsuranceValue().convertToRub();
}

void LoanAgreement::terminateLoan(Exhibit& exhibit) {
    if (!approved_) {
        throw LoanAgreementException("Cannot terminate unapproved loan agreement", agreementId_);
    }
    approved_ = false;
    if (exhibit.status() == ExhibitStatus::OnLoan) {
        ConditionReport report = exhibit.condition();
        exhibit.updateCondition(report);
    }
}

bool LoanAgreement::isOverdue(const std::string& currentDate) const {
    return approved_ && currentDate > endDate_;
}

} // namespace museum
