#pragma once

#include "exceptions/museum_exception.hpp"

#include <string>

namespace museum {

class VisitorNotFoundException : public MuseumException {
public:
    explicit VisitorNotFoundException(const std::string& message, const std::string& context = "");
};

} // namespace museum
