#pragma once

#include "exceptions/museum_exception.hpp"

#include <string>

namespace museum {

class RestorationException : public MuseumException {
public:
    explicit RestorationException(const std::string& message, const std::string& context = "");
};

} // namespace museum
