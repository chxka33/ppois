#include "common/contact_info.hpp"

#include <cctype>
#include <utility>

namespace museum {

namespace {
constexpr int kMinPhoneDigits = 7;
} // namespace

ContactInfo::ContactInfo(std::string email, std::string phone, std::string preferredChannel)
    : email_(std::move(email)), phone_(std::move(phone)), preferredChannel_(std::move(preferredChannel)) {}

bool ContactInfo::validateEmail() const {
    const auto atPos = email_.find('@');
    if (atPos == std::string::npos || atPos == 0) {
        return false;
    }
    const auto dotPos = email_.find('.', atPos + 1);
    return dotPos != std::string::npos && dotPos + 1 < email_.size();
}

bool ContactInfo::validatePhone() const {
    int digitCount = 0;
    for (unsigned char ch : phone_) {
        if (std::isdigit(ch) != 0) {
            ++digitCount;
        }
    }
    return digitCount >= kMinPhoneDigits;
}

std::string ContactInfo::formatContactCard() const {
    return "Email: " + email_ + " | Phone: " + phone_ + " (preferred: " + preferredChannel_ + ")";
}

} // namespace museum
