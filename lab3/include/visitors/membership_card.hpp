#pragma once

#include "common/money.hpp"

#include <string>

namespace museum {

class MembershipCard {
public:
    MembershipCard() = default;
    MembershipCard(std::string cardNumber, std::string tierName, double discountPercent, int expiryYear, bool active);

    const std::string& cardNumber() const noexcept { return cardNumber_; }
    const std::string& tierName() const noexcept { return tierName_; }
    double discountPercent() const noexcept { return discountPercent_; }
    int expiryYear() const noexcept { return expiryYear_; }
    bool isActive() const noexcept { return active_; }

    bool isValidForYear(int year) const;
    Money calculateDiscountedPrice(const Money& basePrice) const;
    void upgradeTier(const std::string& newTier, double newDiscount);

private:
    std::string cardNumber_;
    std::string tierName_;
    double discountPercent_ = 0.0;
    int expiryYear_ = 2026;
    bool active_ = false;
};

} // namespace museum
