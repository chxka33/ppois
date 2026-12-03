#include "exceptions/insufficient_funds_exception.hpp"

namespace museum {

InsufficientFundsException::InsufficientFundsException(const std::string& message, const std::string& context)
    : MuseumException(message, "ERR_INSUFFICIENT_FUNDS", context) {}

} // namespace museum
