#include "exceptions/restoration_exception.hpp"

namespace museum {

RestorationException::RestorationException(const std::string& message, const std::string& context)
    : MuseumException(message, "ERR_RESTORATION", context) {}

} // namespace museum
