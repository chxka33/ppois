#pragma once

#include "common/money.hpp"
#include "finance/souvenir_item.hpp"

#include <string>
#include <vector>

namespace museum {

class MuseumShop {
public:
    MuseumShop() = default;
    explicit MuseumShop(std::string shopId);

    const std::string& shopId() const noexcept { return shopId_; }
    const std::vector<SouvenirItem>& inventory() const noexcept { return inventory_; }
    const Money& shopRevenue() const noexcept { return shopRevenue_; }

    void addProduct(const SouvenirItem& item);
    Money purchaseItem(const std::string& sku, int quantity);
    Money calculateInventoryValue() const;
    int getLowStockCount(int threshold = 5) const;

private:
    std::string shopId_;
    std::vector<SouvenirItem> inventory_;
    Money shopRevenue_;
};

} // namespace museum
