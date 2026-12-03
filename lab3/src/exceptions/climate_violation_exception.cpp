#include "exceptions/climate_violation_exception.hpp"

namespace museum {

ClimateViolationException::ClimateViolationException(const std::string& message, const std::string& context)
    : MuseumException(message, "ERR_CLIMATE_VIOLATION", context) {}

} // namespace museum
