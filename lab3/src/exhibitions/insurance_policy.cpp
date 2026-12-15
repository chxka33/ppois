#include "exhibitions/insurance_policy.hpp"

#include <algorithm>
#include <utility>

namespace museum {

InsurancePolicy::InsurancePolicy(std::string policyNumber, std::string providerName,
                                 Money coverageLimit, Money premium)
    : policyNumber_(std::move(policyNumber)),
      providerName_(std::move(providerName)),
      coverageLimit_(std::move(coverageLimit)),
      premium_(std::move(premium)) {}

void InsurancePolicy::addCoveredExhibit(const Exhibit& exhibit) {
    if (std::find(coveredExhibitIds_.begin(), coveredExhibitIds_.end(), exhibit.inventoryId()) ==
        coveredExhibitIds_.end()) {
        coveredExhibitIds_.push_back(exhibit.inventoryId());
    }
}

bool InsurancePolicy::checkCoverageSufficiency(const Money& totalInsuredValue) const {
    return coverageLimit_.convertToRub() >= totalInsuredValue.convertToRub();
}

Money InsurancePolicy::calculateTotalInsuredValue(const std::vector<std::shared_ptr<Exhibit>>& exhibits) const {
    Money total(0.0);
    for (const auto& exhibit : exhibits) {
        if (!exhibit) {
            continue;
        }
        const bool isCovered = std::find(coveredExhibitIds_.begin(), coveredExhibitIds_.end(),
                                         exhibit->inventoryId()) != coveredExhibitIds_.end();
        if (isCovered) {
            total = total.add(exhibit->calculateInsuranceValue());
        }
    }
    return total;
}

} // namespace museum
