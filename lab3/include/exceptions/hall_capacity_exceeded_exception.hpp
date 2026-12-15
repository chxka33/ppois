#pragma once

#include "exceptions/museum_exception.hpp"

#include <string>

namespace museum {

class HallCapacityExceededException : public MuseumException {
public:
    explicit HallCapacityExceededException(const std::string& message, const std::string& context = "");
};

} // namespace museum
