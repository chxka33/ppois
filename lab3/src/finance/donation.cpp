#include "finance/donation.hpp"

#include <utility>

namespace museum {

Donation::Donation(std::string donationId, std::string donorName, Money amount, std::string purpose, std::string date)
    : donationId_(std::move(donationId)),
      donorName_(std::move(donorName)),
      amount_(std::move(amount)),
      purpose_(std::move(purpose)),
      date_(std::move(date)) {}

bool Donation::isRestricted() const {
    return !purpose_.empty() && purpose_ != "General";
}

std::string Donation::formatReceipt() const {
    return "Receipt " + donationId_ + ": " + donorName_ + " donated " +
           std::to_string(amount_.amount()) + " " + amount_.currency() + " for " + purpose_;
}

} // namespace museum
