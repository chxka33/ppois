#pragma once

#include "exceptions/museum_exception.hpp"

#include <string>

namespace museum {

class InvalidTicketException : public MuseumException {
public:
    explicit InvalidTicketException(const std::string& message, const std::string& context = "");
};

} // namespace museum
