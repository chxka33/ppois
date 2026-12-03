#pragma once

#include "common/money.hpp"

#include <string>

namespace museum {

class SouvenirItem {
public:
    SouvenirItem() = default;
    SouvenirItem(std::string sku, std::string name, Money price, int stockQuantity);

    const std::string& sku() const noexcept { return sku_; }
    const std::string& name() const noexcept { return name_; }
    const Money& price() const noexcept { return price_; }
    int stockQuantity() const noexcept { return stockQuantity_; }

    bool isInStock(int quantity = 1) const;
    Money sellUnits(int quantity);
    void restock(int quantity);

private:
    std::string sku_;
    std::string name_;
    Money price_;
    int stockQuantity_ = 0;
};

} // namespace museum
