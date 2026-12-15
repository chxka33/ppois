#pragma once

#include "exceptions/museum_exception.hpp"

#include <string>

namespace museum {

class ExhibitNotFoundException : public MuseumException {
public:
    explicit ExhibitNotFoundException(const std::string& message, const std::string& context = "");
};

} // namespace museum
