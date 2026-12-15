#pragma once

#include "exceptions/museum_exception.hpp"

#include <string>

namespace museum {

class ExhibitUnavailableException : public MuseumException {
public:
    explicit ExhibitUnavailableException(const std::string& message, const std::string& context = "");
};

} // namespace museum
