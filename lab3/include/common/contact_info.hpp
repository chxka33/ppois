#pragma once

#include <string>

namespace museum {

class ContactInfo {
public:
    ContactInfo() = default;
    ContactInfo(std::string email, std::string phone, std::string preferredChannel = "email");

    const std::string& email() const noexcept { return email_; }
    const std::string& phone() const noexcept { return phone_; }
    const std::string& preferredChannel() const noexcept { return preferredChannel_; }

    bool validateEmail() const;
    bool validatePhone() const;
    std::string formatContactCard() const;

private:
    std::string email_;
    std::string phone_;
    std::string preferredChannel_ = "email";
};

} // namespace museum
