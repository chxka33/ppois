#pragma once

#include "exceptions/museum_exception.hpp"

#include <string>

namespace museum {

class InsufficientFundsException : public MuseumException {
public:
    explicit InsufficientFundsException(const std::string& message, const std::string& context = "");
};

} // namespace museum
