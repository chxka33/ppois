#include "exceptions/loan_agreement_exception.hpp"

namespace museum {

LoanAgreementException::LoanAgreementException(const std::string& message, const std::string& context)
    : MuseumException(message, "ERR_LOAN_AGREEMENT", context) {}

} // namespace museum
