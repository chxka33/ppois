#pragma once

#include "exceptions/museum_exception.hpp"

#include <string>

namespace museum {

class TourScheduleConflictException : public MuseumException {
public:
    explicit TourScheduleConflictException(const std::string& message, const std::string& context = "");
};

} // namespace museum
