#include "exceptions/security_breach_exception.hpp"

namespace museum {

SecurityBreachException::SecurityBreachException(const std::string& message, const std::string& context)
    : MuseumException(message, "ERR_SECURITY_BREACH", context) {}

} // namespace museum
