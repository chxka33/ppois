#pragma once

#include "exceptions/museum_exception.hpp"

#include <string>

namespace museum {

class SecurityBreachException : public MuseumException {
public:
    explicit SecurityBreachException(const std::string& message, const std::string& context = "");
};

} // namespace museum
