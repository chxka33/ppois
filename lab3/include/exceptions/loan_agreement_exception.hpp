#pragma once

#include "exceptions/museum_exception.hpp"

#include <string>

namespace museum {

class LoanAgreementException : public MuseumException {
public:
    explicit LoanAgreementException(const std::string& message, const std::string& context = "");
};

} // namespace museum
