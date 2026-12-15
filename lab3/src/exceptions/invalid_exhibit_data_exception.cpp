#include "exceptions/invalid_exhibit_data_exception.hpp"

namespace museum {

InvalidExhibitDataException::InvalidExhibitDataException(const std::string& message, const std::string& context)
    : MuseumException(message, "ERR_INVALID_EXHIBIT", context) {}

} // namespace museum
