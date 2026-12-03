#include "finance/budget_account.hpp"
#include "exceptions/insufficient_funds_exception.hpp"

#include <utility>

namespace museum {

BudgetAccount::BudgetAccount(std::string accountId, std::string departmentName, Money balance)
    : accountId_(std::move(accountId)),
      departmentName_(std::move(departmentName)),
      balance_(std::move(balance)),
      spentAmount_(0.0) {}

void BudgetAccount::deposit(const Money& amount) {
    balance_ = balance_.add(amount);
}

void BudgetAccount::acceptDonation(const Donation& donation) {
    deposit(donation.amount());
}

void BudgetAccount::withdraw(const Money& amount) {
    if (!hasSufficientFunds(amount)) {
        throw InsufficientFundsException("Insufficient budget funds", departmentName_);
    }
    balance_ = balance_.subtract(amount);
    spentAmount_ = spentAmount_.add(amount);
}

bool BudgetAccount::hasSufficientFunds(const Money& amount) const {
    return balance_.convertToRub() >= amount.convertToRub();
}

double BudgetAccount::calculateRemainingRatio() const {
    const double totalRub = balance_.convertToRub() + spentAmount_.convertToRub();
    if (totalRub <= 0.0) {
        return 0.0;
    }
    return balance_.convertToRub() / totalRub;
}

} // namespace museum
