#include "finance/museum_shop.hpp"
#include "exceptions/exhibit_not_found_exception.hpp"

#include <utility>

namespace museum {

MuseumShop::MuseumShop(std::string shopId) : shopId_(std::move(shopId)), shopRevenue_(0.0) {}

void MuseumShop::addProduct(const SouvenirItem& item) {
    inventory_.push_back(item);
}

Money MuseumShop::purchaseItem(const std::string& sku, int quantity) {
    for (auto& item : inventory_) {
        if (item.sku() == sku) {
            Money sale = item.sellUnits(quantity);
            shopRevenue_ = shopRevenue_.add(sale);
            return sale;
        }
    }
    throw ExhibitNotFoundException("Souvenir SKU not found in shop", sku);
}

Money MuseumShop::calculateInventoryValue() const {
    Money total(0.0);
    for (const auto& item : inventory_) {
        Money itemVal(item.price().amount() * static_cast<double>(item.stockQuantity()),
                      item.price().currency(), item.price().exchangeRateToRub());
        total = total.add(itemVal);
    }
    return total;
}

int MuseumShop::getLowStockCount(int threshold) const {
    int count = 0;
    for (const auto& item : inventory_) {
        if (item.stockQuantity() <= threshold) {
            ++count;
        }
    }
    return count;
}

} // namespace museum
