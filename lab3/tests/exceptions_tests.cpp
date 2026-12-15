#include <catch2/catch_test_macros.hpp>

#include <stdexcept>
#include <string>

#include "exceptions/climate_violation_exception.hpp"
#include "exceptions/exhibit_not_found_exception.hpp"
#include "exceptions/exhibit_unavailable_exception.hpp"
#include "exceptions/hall_capacity_exceeded_exception.hpp"
#include "exceptions/insufficient_funds_exception.hpp"
#include "exceptions/invalid_exhibit_data_exception.hpp"
#include "exceptions/invalid_ticket_exception.hpp"
#include "exceptions/loan_agreement_exception.hpp"
#include "exceptions/museum_exception.hpp"
#include "exceptions/restoration_exception.hpp"
#include "exceptions/security_breach_exception.hpp"
#include "exceptions/tour_schedule_conflict_exception.hpp"
#include "exceptions/visitor_not_found_exception.hpp"

using namespace museum;

namespace {

template <typename ExceptionT>
void verifyException(const std::string& expectedCode) {
    ExceptionT withoutCtx("Failure message");
    CHECK(std::string(withoutCtx.what()) == "Failure message");
    CHECK(withoutCtx.errorCode() == expectedCode);
    CHECK(withoutCtx.context().empty());
    CHECK(withoutCtx.formatDetailedMessage() == "[" + expectedCode + "] Failure message");

    ExceptionT withCtx("Failure message", "OBJ-42");
    CHECK(withCtx.errorCode() == expectedCode);
    CHECK(withCtx.context() == "OBJ-42");
    CHECK(withCtx.formatDetailedMessage() == "[" + expectedCode + "] Failure message (context: OBJ-42)");

    bool caughtAsBase = false;
    try {
        throw withCtx;
    } catch (const MuseumException& ex) {
        caughtAsBase = (ex.errorCode() == expectedCode && ex.context() == "OBJ-42");
    }
    CHECK(caughtAsBase);

    bool caughtAsStd = false;
    try {
        throw withoutCtx;
    } catch (const std::runtime_error& ex) {
        caughtAsStd = (std::string(ex.what()) == "Failure message");
    }
    CHECK(caughtAsStd);
}

} // namespace

TEST_CASE("MuseumException: base error code, context and message formatting", "[exceptions]") {
    MuseumException baseNoCtx("Base error", "ERR_CUSTOM");
    CHECK(std::string(baseNoCtx.what()) == "Base error");
    CHECK(baseNoCtx.errorCode() == "ERR_CUSTOM");
    CHECK(baseNoCtx.context().empty());
    CHECK(baseNoCtx.formatDetailedMessage() == "[ERR_CUSTOM] Base error");

    MuseumException baseWithCtx("Base error", "ERR_CUSTOM", "Hall-1");
    CHECK(baseWithCtx.context() == "Hall-1");
    CHECK(baseWithCtx.formatDetailedMessage() == "[ERR_CUSTOM] Base error (context: Hall-1)");
}

TEST_CASE("Specific museum exception subclasses expose expected error codes", "[exceptions]") {
    verifyException<ClimateViolationException>("ERR_CLIMATE_VIOLATION");
    verifyException<ExhibitNotFoundException>("ERR_EXHIBIT_NOT_FOUND");
    verifyException<ExhibitUnavailableException>("ERR_EXHIBIT_UNAVAILABLE");
    verifyException<HallCapacityExceededException>("ERR_HALL_CAPACITY");
    verifyException<InsufficientFundsException>("ERR_INSUFFICIENT_FUNDS");
    verifyException<InvalidExhibitDataException>("ERR_INVALID_EXHIBIT");
    verifyException<InvalidTicketException>("ERR_INVALID_TICKET");
    verifyException<LoanAgreementException>("ERR_LOAN_AGREEMENT");
    verifyException<RestorationException>("ERR_RESTORATION");
    verifyException<SecurityBreachException>("ERR_SECURITY_BREACH");
    verifyException<TourScheduleConflictException>("ERR_TOUR_CONFLICT");
    verifyException<VisitorNotFoundException>("ERR_VISITOR_NOT_FOUND");
}
