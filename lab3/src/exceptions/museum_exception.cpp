#include "exceptions/museum_exception.hpp"

#include <utility>

namespace museum {

MuseumException::MuseumException(const std::string& message, std::string errorCode, std::string context)
    : std::runtime_error(message), errorCode_(std::move(errorCode)), context_(std::move(context)) {}

const std::string& MuseumException::errorCode() const noexcept {
    return errorCode_;
}

const std::string& MuseumException::context() const noexcept {
    return context_;
}

std::string MuseumException::formatDetailedMessage() const {
    if (context_.empty()) {
        return "[" + errorCode_ + "] " + what();
    }
    return "[" + errorCode_ + "] " + what() + " (context: " + context_ + ")";
}

} // namespace museum
