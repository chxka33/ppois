#pragma once

#include "finance/donation.hpp"
#include "common/money.hpp"

#include <string>

namespace museum {

class BudgetAccount {
public:
    BudgetAccount() = default;
    BudgetAccount(std::string accountId, std::string departmentName, Money balance);

    const std::string& accountId() const noexcept { return accountId_; }
    const std::string& departmentName() const noexcept { return departmentName_; }
    const Money& balance() const noexcept { return balance_; }
    const Money& spentAmount() const noexcept { return spentAmount_; }

    void deposit(const Money& amount);
    void acceptDonation(const Donation& donation);
    void withdraw(const Money& amount);
    bool hasSufficientFunds(const Money& amount) const;
    double calculateRemainingRatio() const;

private:
    std::string accountId_;
    std::string departmentName_;
    Money balance_;
    Money spentAmount_;
};

} // namespace museum
