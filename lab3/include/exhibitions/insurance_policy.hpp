#pragma once

#include "exhibits/exhibit.hpp"
#include "common/money.hpp"

#include <memory>
#include <string>
#include <vector>

namespace museum {

class InsurancePolicy {
public:
    InsurancePolicy() = default;
    InsurancePolicy(std::string policyNumber, std::string providerName, Money coverageLimit, Money premium);

    const std::string& policyNumber() const noexcept { return policyNumber_; }
    const std::string& providerName() const noexcept { return providerName_; }
    const Money& coverageLimit() const noexcept { return coverageLimit_; }
    const Money& premium() const noexcept { return premium_; }
    const std::vector<std::string>& coveredExhibitIds() const noexcept { return coveredExhibitIds_; }

    void addCoveredExhibit(const Exhibit& exhibit);
    bool checkCoverageSufficiency(const Money& totalInsuredValue) const;
    Money calculateTotalInsuredValue(const std::vector<std::shared_ptr<Exhibit>>& exhibits) const;

private:
    std::string policyNumber_;
    std::string providerName_;
    Money coverageLimit_;
    Money premium_;
    std::vector<std::string> coveredExhibitIds_;
};

} // namespace museum
