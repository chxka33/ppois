#include "finance/souvenir_item.hpp"
#include "exceptions/insufficient_funds_exception.hpp"

#include <algorithm>
#include <utility>

namespace museum {

SouvenirItem::SouvenirItem(std::string sku, std::string name, Money price, int stockQuantity)
    : sku_(std::move(sku)),
      name_(std::move(name)),
      price_(std::move(price)),
      stockQuantity_(std::max(0, stockQuantity)) {}

bool SouvenirItem::isInStock(int quantity) const {
    return quantity > 0 && stockQuantity_ >= quantity;
}

Money SouvenirItem::sellUnits(int quantity) {
    if (!isInStock(quantity)) {
        throw InsufficientFundsException("Insufficient souvenir stock", sku_);
    }
    stockQuantity_ -= quantity;
    return Money(price_.amount() * static_cast<double>(quantity), price_.currency(), price_.exchangeRateToRub());
}

void SouvenirItem::restock(int quantity) {
    if (quantity > 0) {
        stockQuantity_ += quantity;
    }
}

} // namespace museum
