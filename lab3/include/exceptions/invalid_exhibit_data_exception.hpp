#pragma once

#include "exceptions/museum_exception.hpp"

#include <string>

namespace museum {

class InvalidExhibitDataException : public MuseumException {
public:
    explicit InvalidExhibitDataException(const std::string& message, const std::string& context = "");
};

} // namespace museum
