#pragma once

#include "common/address.hpp"
#include "common/contact_info.hpp"

#include <string>

namespace museum {

class PartnerMuseum {
public:
    PartnerMuseum() = default;
    PartnerMuseum(std::string institutionId, std::string name, Address address,
                  ContactInfo contact, int trustRating);

    const std::string& institutionId() const noexcept { return institutionId_; }
    const std::string& name() const noexcept { return name_; }
    const Address& address() const noexcept { return address_; }
    const ContactInfo& contact() const noexcept { return contact_; }
    int trustRating() const noexcept { return trustRating_; }

    bool isTrustedPartner() const;
    void updateTrustRating(int newRating);
    std::string formatPartnerProfile() const;

private:
    std::string institutionId_;
    std::string name_;
    Address address_;
    ContactInfo contact_;
    int trustRating_ = 5;
};

} // namespace museum
