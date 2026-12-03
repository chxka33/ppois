#pragma once

#include <stdexcept>
#include <string>

namespace museum {

class MuseumException : public std::runtime_error {
public:
    MuseumException(const std::string& message, std::string errorCode, std::string context = "");

    const std::string& errorCode() const noexcept;
    const std::string& context() const noexcept;
    std::string formatDetailedMessage() const;

private:
    std::string errorCode_;
    std::string context_;
};

} // namespace museum
