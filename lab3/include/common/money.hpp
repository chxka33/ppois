#pragma once

#include <string>

namespace museum {

class Money {
public:
    Money() = default;
    Money(double amount, std::string currency = "RUB", double exchangeRateToRub = 1.0);

    double amount() const noexcept { return amount_; }
    const std::string& currency() const noexcept { return currency_; }
    double exchangeRateToRub() const noexcept { return exchangeRateToRub_; }

    Money add(const Money& other) const;
    Money subtract(const Money& other) const;
    double convertToRub() const;
    Money applyDiscount(double percent) const;

private:
    double amount_ = 0.0;
    std::string currency_ = "RUB";
    double exchangeRateToRub_ = 1.0;
};

} // namespace museum
