#include "exceptions/invalid_ticket_exception.hpp"

namespace museum {

InvalidTicketException::InvalidTicketException(const std::string& message, const std::string& context)
    : MuseumException(message, "ERR_INVALID_TICKET", context) {}

} // namespace museum
