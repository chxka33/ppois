#include "common/address.hpp"

#include <algorithm>
#include <cctype>
#include <utility>

namespace museum {

namespace {
constexpr int kMinPostalCodeLength = 5;
constexpr int kMaxPostalCodeLength = 10;
} // namespace

Address::Address(std::string country, std::string city, std::string street, std::string building, std::string postalCode)
    : country_(std::move(country)),
      city_(std::move(city)),
      street_(std::move(street)),
      building_(std::move(building)),
      postalCode_(std::move(postalCode)) {}

std::string Address::formatFullAddress() const {
    return postalCode_ + ", " + country_ + ", " + city_ + ", " + street_ + ", " + building_;
}

bool Address::isSameCity(const Address& other) const {
    return city_ == other.city_ && country_ == other.country_;
}

bool Address::validatePostalCode() const {
    const auto len = static_cast<int>(postalCode_.size());
    if (len < kMinPostalCodeLength || len > kMaxPostalCodeLength) {
        return false;
    }
    return std::all_of(postalCode_.begin(), postalCode_.end(), [](unsigned char ch) {
        return std::isalnum(ch) != 0 || ch == '-';
    });
}

} // namespace museum
