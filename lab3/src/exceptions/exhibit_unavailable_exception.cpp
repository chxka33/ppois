#include "exceptions/exhibit_unavailable_exception.hpp"

namespace museum {

ExhibitUnavailableException::ExhibitUnavailableException(const std::string& message, const std::string& context)
    : MuseumException(message, "ERR_EXHIBIT_UNAVAILABLE", context) {}

} // namespace museum
