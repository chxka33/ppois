#include "exhibitions/partner_museum.hpp"

#include <algorithm>
#include <utility>

namespace museum {

namespace {
constexpr int kMinTrustRating = 1;
constexpr int kMaxTrustRating = 10;
constexpr int kTrustedPartnerThreshold = 7;
} // namespace

PartnerMuseum::PartnerMuseum(std::string institutionId, std::string name, Address address,
                             ContactInfo contact, int trustRating)
    : institutionId_(std::move(institutionId)),
      name_(std::move(name)),
      address_(std::move(address)),
      contact_(std::move(contact)),
      trustRating_(std::clamp(trustRating, kMinTrustRating, kMaxTrustRating)) {}

bool PartnerMuseum::isTrustedPartner() const {
    return trustRating_ >= kTrustedPartnerThreshold;
}

void PartnerMuseum::updateTrustRating(int newRating) {
    trustRating_ = std::clamp(newRating, kMinTrustRating, kMaxTrustRating);
}

std::string PartnerMuseum::formatPartnerProfile() const {
    return name_ + " (" + address_.city() + ") | Trust: " + std::to_string(trustRating_) + "/10";
}

} // namespace museum
