#pragma once

#include <string>

namespace museum {

class Address {
public:
    Address() = default;
    Address(std::string country, std::string city, std::string street, std::string building, std::string postalCode);

    const std::string& country() const noexcept { return country_; }
    const std::string& city() const noexcept { return city_; }
    const std::string& street() const noexcept { return street_; }
    const std::string& building() const noexcept { return building_; }
    const std::string& postalCode() const noexcept { return postalCode_; }

    std::string formatFullAddress() const;
    bool isSameCity(const Address& other) const;
    bool validatePostalCode() const;

private:
    std::string country_;
    std::string city_;
    std::string street_;
    std::string building_;
    std::string postalCode_;
};

} // namespace museum
