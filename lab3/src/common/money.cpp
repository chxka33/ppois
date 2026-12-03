#include "common/money.hpp"
#include "exceptions/insufficient_funds_exception.hpp"

#include <utility>

namespace museum {

namespace {
constexpr double kPercentScale = 100.0;
} // namespace

Money::Money(double amount, std::string currency, double exchangeRateToRub)
    : amount_(amount), currency_(std::move(currency)), exchangeRateToRub_(exchangeRateToRub) {
    if (exchangeRateToRub_ <= 0.0) {
        throw InsufficientFundsException("Exchange rate must be positive", currency_);
    }
}

Money Money::add(const Money& other) const {
    const double totalRub = convertToRub() + other.convertToRub();
    return Money(totalRub / exchangeRateToRub_, currency_, exchangeRateToRub_);
}

Money Money::subtract(const Money& other) const {
    const double resultRub = convertToRub() - other.convertToRub();
    if (resultRub < 0.0) {
        throw InsufficientFundsException("Resulting monetary balance cannot be negative", currency_);
    }
    return Money(resultRub / exchangeRateToRub_, currency_, exchangeRateToRub_);
}

double Money::convertToRub() const {
    return amount_ * exchangeRateToRub_;
}

Money Money::applyDiscount(double percent) const {
    if (percent < 0.0 || percent > kPercentScale) {
        throw InsufficientFundsException("Discount percent out of bounds", currency_);
    }
    const double factor = (kPercentScale - percent) / kPercentScale;
    return Money(amount_ * factor, currency_, exchangeRateToRub_);
}

} // namespace museum
