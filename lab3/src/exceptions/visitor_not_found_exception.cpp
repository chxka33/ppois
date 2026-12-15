#include "exceptions/visitor_not_found_exception.hpp"

namespace museum {

VisitorNotFoundException::VisitorNotFoundException(const std::string& message, const std::string& context)
    : MuseumException(message, "ERR_VISITOR_NOT_FOUND", context) {}

} // namespace museum
