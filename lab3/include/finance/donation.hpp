#pragma once

#include "common/money.hpp"

#include <string>

namespace museum {

class Donation {
public:
    Donation() = default;
    Donation(std::string donationId, std::string donorName, Money amount, std::string purpose, std::string date);

    const std::string& donationId() const noexcept { return donationId_; }
    const std::string& donorName() const noexcept { return donorName_; }
    const Money& amount() const noexcept { return amount_; }
    const std::string& purpose() const noexcept { return purpose_; }
    const std::string& date() const noexcept { return date_; }

    bool isRestricted() const;
    std::string formatReceipt() const;

private:
    std::string donationId_;
    std::string donorName_;
    Money amount_;
    std::string purpose_;
    std::string date_;
};

} // namespace museum
