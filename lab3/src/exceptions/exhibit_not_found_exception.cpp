#include "exceptions/exhibit_not_found_exception.hpp"

namespace museum {

ExhibitNotFoundException::ExhibitNotFoundException(const std::string& message, const std::string& context)
    : MuseumException(message, "ERR_EXHIBIT_NOT_FOUND", context) {}

} // namespace museum
