#pragma once

#include "exceptions/museum_exception.hpp"

#include <string>

namespace museum {

class ClimateViolationException : public MuseumException {
public:
    explicit ClimateViolationException(const std::string& message, const std::string& context = "");
};

} // namespace museum
