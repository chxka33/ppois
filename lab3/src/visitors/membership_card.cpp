#include "visitors/membership_card.hpp"

#include <algorithm>
#include <utility>

namespace museum {

namespace {
constexpr double kMaxDiscountPercent = 100.0;
} // namespace

MembershipCard::MembershipCard(std::string cardNumber, std::string tierName, double discountPercent,
                               int expiryYear, bool active)
    : cardNumber_(std::move(cardNumber)),
      tierName_(std::move(tierName)),
      discountPercent_(std::clamp(discountPercent, 0.0, kMaxDiscountPercent)),
      expiryYear_(expiryYear),
      active_(active) {}

bool MembershipCard::isValidForYear(int year) const {
    return active_ && year <= expiryYear_;
}

Money MembershipCard::calculateDiscountedPrice(const Money& basePrice) const {
    if (!active_) {
        return basePrice;
    }
    return basePrice.applyDiscount(discountPercent_);
}

void MembershipCard::upgradeTier(const std::string& newTier, double newDiscount) {
    tierName_ = newTier;
    discountPercent_ = std::clamp(newDiscount, 0.0, kMaxDiscountPercent);
    active_ = true;
}

} // namespace museum
