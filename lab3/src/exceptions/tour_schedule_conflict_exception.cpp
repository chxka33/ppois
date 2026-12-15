#include "exceptions/tour_schedule_conflict_exception.hpp"

namespace museum {

TourScheduleConflictException::TourScheduleConflictException(const std::string& message, const std::string& context)
    : MuseumException(message, "ERR_TOUR_CONFLICT", context) {}

} // namespace museum
