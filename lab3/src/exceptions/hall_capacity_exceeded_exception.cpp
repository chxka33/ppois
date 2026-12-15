#include "exceptions/hall_capacity_exceeded_exception.hpp"

namespace museum {

HallCapacityExceededException::HallCapacityExceededException(const std::string& message, const std::string& context)
    : MuseumException(message, "ERR_HALL_CAPACITY", context) {}

} // namespace museum
