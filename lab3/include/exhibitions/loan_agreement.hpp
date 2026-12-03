#pragma once

#include "exhibits/exhibit.hpp"
#include "common/money.hpp"
#include "exhibitions/partner_museum.hpp"

#include <string>

namespace museum {

class LoanAgreement {
public:
    LoanAgreement() = default;
    LoanAgreement(std::string agreementId, std::string exhibitId, PartnerMuseum partner, bool isOutgoing,
                  std::string startDate, std::string endDate, Money insuredAmount);

    const std::string& agreementId() const noexcept { return agreementId_; }
    const std::string& exhibitId() const noexcept { return exhibitId_; }
    const PartnerMuseum& partner() const noexcept { return partner_; }
    bool isOutgoing() const noexcept { return isOutgoing_; }
    const std::string& startDate() const noexcept { return startDate_; }
    const std::string& endDate() const noexcept { return endDate_; }
    const Money& insuredAmount() const noexcept { return insuredAmount_; }
    bool isApproved() const noexcept { return approved_; }

    void approveAgreement(Exhibit& exhibit);
    bool verifyInsuranceCoverage(const Exhibit& exhibit) const;
    void terminateLoan(Exhibit& exhibit);
    bool isOverdue(const std::string& currentDate) const;

private:
    std::string agreementId_;
    std::string exhibitId_;
    PartnerMuseum partner_;
    bool isOutgoing_ = true;
    std::string startDate_;
    std::string endDate_;
    Money insuredAmount_;
    bool approved_ = false;
};

} // namespace museum
