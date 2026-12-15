#include <catch2/catch_approx.hpp>
#include <catch2/catch_test_macros.hpp>

#include <memory>

#include "exceptions/exhibit_unavailable_exception.hpp"
#include "exceptions/insufficient_funds_exception.hpp"
#include "exceptions/loan_agreement_exception.hpp"
#include "exceptions/tour_schedule_conflict_exception.hpp"
#include "exceptions/visitor_not_found_exception.hpp"
#include "exhibitions/exhibition.hpp"
#include "exhibitions/exhibition_catalog.hpp"
#include "exhibitions/guided_tour.hpp"
#include "exhibitions/insurance_policy.hpp"
#include "exhibitions/loan_agreement.hpp"
#include "exhibitions/partner_museum.hpp"
#include "exhibitions/tour_schedule.hpp"

using namespace museum;

namespace {

std::shared_ptr<Exhibit> makeExhibitionExhibit(const std::string& id, const std::string& title,
                                               double valueRub = 100000.0, bool verified = true) {
    return std::make_shared<Exhibit>(
        id,
        title,
        1910,
        Money(valueRub, "RUB", 1.0),
        Dimensions(60.0, 80.0, 10.0, 12.0),
        Material("Oil on canvas", 2, 20.0, 50.0),
        HistoricalPeriod("Modern", 1850, 1950, "Europe"),
        Author("Artist", 1870, 1930, "Belarusian", ""),
        ProvenanceRecord("2020-01-01", "Collection", "Purchase", verified, verified ? "DOC-" + id : ""),
        ConditionReport("2026-01-01", "Curator", 9, "Intact", false));
}

} // namespace

TEST_CASE("ExhibitionCatalog: entries, printing cost and table of contents", "[exhibitions][ExhibitionCatalog]") {
    ExhibitionCatalog defCatalog;
    CHECK(defCatalog.catalogId().empty());
    CHECK(defCatalog.entries().empty());

    ExhibitionCatalog catalog("CAT-1", "EXH-1", "EN", Money(250.0));
    CHECK(catalog.catalogId() == "CAT-1");
    CHECK(catalog.exhibitionId() == "EXH-1");
    CHECK(catalog.language() == "EN");
    CHECK(catalog.printPrice().amount() == Catch::Approx(250.0));

    auto ex1 = makeExhibitionExhibit("EX-1", "Morning Light");
    auto ex2 = makeExhibitionExhibit("EX-2", "Winter River");
    catalog.addEntry(*ex1);
    catalog.addEntry(*ex2);
    CHECK(catalog.entries().size() == 2);

    std::string toc = catalog.generateTableOfContents();
    CHECK(toc == "Catalog CAT-1 (EN):\n1. EX-1 - Morning Light\n2. EX-2 - Winter River\n");

    catalog.removeEntry("EX-1");
    catalog.removeEntry("MISSING");
    CHECK(catalog.entries().size() == 1);
    CHECK(catalog.entries().front() == "EX-2 - Winter River");

    CHECK(catalog.calculatePrintCost(0).amount() == Catch::Approx(0.0));
    CHECK(catalog.calculatePrintCost(4).amount() == Catch::Approx(1000.0));
    CHECK_THROWS_AS(catalog.calculatePrintCost(-1), InsufficientFundsException);
}

TEST_CASE("Exhibition: hall assignment, featured exhibits, activation and date range", "[exhibitions][Exhibition]") {
    Exhibition defExh;
    CHECK_FALSE(defExh.isActive());

    Exhibition exh("EXH-1", "Silver Age", "Modernism", "2026-05-01", "2026-09-30");
    CHECK(exh.exhibitionId() == "EXH-1");
    CHECK(exh.title() == "Silver Age");
    CHECK(exh.theme() == "Modernism");
    CHECK(exh.startDate() == "2026-05-01");
    CHECK(exh.endDate() == "2026-09-30");

    CHECK_THROWS_AS(exh.openExhibition(), ExhibitUnavailableException);

    ExhibitionHall hall("H-1", "Main Hall", 1, 10, ClimateSensor("S-1", "Main", 18.0, 22.0, 45.0, 55.0));
    exh.assignHall(hall);
    exh.assignHall(hall);
    CHECK(exh.hallIds().size() == 1);

    auto ex1 = makeExhibitionExhibit("EX-1", "Portrait");
    exh.addFeaturedExhibit(*ex1);
    exh.addFeaturedExhibit(*ex1);
    CHECK(exh.featuredExhibitIds().size() == 1);

    CHECK_FALSE(exh.isRunningOnDate("2026-06-01"));
    exh.openExhibition();
    CHECK(exh.isActive());
    CHECK(exh.isRunningOnDate("2026-05-01"));
    CHECK(exh.isRunningOnDate("2026-07-15"));
    CHECK(exh.isRunningOnDate("2026-09-30"));
    CHECK_FALSE(exh.isRunningOnDate("2026-04-30"));
    CHECK_FALSE(exh.isRunningOnDate("2026-10-01"));

    exh.closeExhibition();
    CHECK_FALSE(exh.isActive());
    CHECK_FALSE(exh.isRunningOnDate("2026-07-15"));
}

TEST_CASE("GuidedTour and TourSchedule: registration, capacity and guide conflicts", "[exhibitions][GuidedTour]") {
    TimeSlot slot1("2026-06-15", 10, 12);
    TimeSlot slotOverlap("2026-06-15", 11, 13);
    TimeSlot slotLater("2026-06-15", 12, 14);
    TimeSlot slotOtherDay("2026-06-16", 10, 12);

    GuidedTour tour1("T-1", "Highlights", "Olga", slot1, "EXH-1", 2);
    CHECK(tour1.tourId() == "T-1");
    CHECK(tour1.title() == "Highlights");
    CHECK(tour1.guideName() == "Olga");
    CHECK(tour1.timeSlot().startHour() == 10);
    CHECK(tour1.exhibitionId() == "EXH-1");
    CHECK(tour1.maxGroupSize() == 2);
    CHECK(tour1.availableSeats() == 2);
    CHECK_FALSE(tour1.isFull());

    Visitor v1("V-1", "Ivan", ContactInfo("i@m.by", "1234567"));
    Visitor v2("V-2", "Anna", ContactInfo("a@m.by", "7654321"));
    Visitor v3("V-3", "Petr", ContactInfo("p@m.by", "1112233"));

    tour1.registerVisitor(v1);
    tour1.registerVisitor(v1);
    CHECK(tour1.registeredVisitorIds().size() == 1);
    CHECK(tour1.availableSeats() == 1);

    tour1.registerVisitor(v2);
    CHECK(tour1.isFull());
    CHECK(tour1.availableSeats() == 0);
    CHECK_THROWS_AS(tour1.registerVisitor(v3), TourScheduleConflictException);

    CHECK_THROWS_AS(tour1.cancelVisitor("UNKNOWN"), VisitorNotFoundException);
    tour1.cancelVisitor("V-1");
    CHECK(tour1.availableSeats() == 1);
    CHECK_FALSE(tour1.isFull());

    TourSchedule schedule("SCH-1");
    CHECK(schedule.scheduleId() == "SCH-1");

    GuidedTour fullTour = tour1;
    fullTour.registerVisitor(v1);
    schedule.addTour(fullTour);

    GuidedTour conflicting("T-2", "Modern", "Olga", slotOverlap, "EXH-1", 5);
    CHECK(schedule.checkGuideConflict("Olga", slotOverlap));
    CHECK_THROWS_AS(schedule.addTour(conflicting), TourScheduleConflictException);

    GuidedTour afternoon("T-3", "Sculptures", "Olga", slotLater, "EXH-1", 5);
    GuidedTour otherGuide("T-4", "Artifacts", "Maxim", slotOverlap, "EXH-1", 5);
    GuidedTour nextDay("T-5", "Portrait", "Olga", slotOtherDay, "EXH-1", 5);

    schedule.addTour(afternoon);
    schedule.addTour(otherGuide);
    schedule.addTour(nextDay);

    CHECK(schedule.tours().size() == 4);
    CHECK(schedule.countToursOnDate("2026-06-15") == 3);
    CHECK(schedule.countToursOnDate("2026-06-16") == 1);
    CHECK(schedule.countToursOnDate("2026-06-17") == 0);

    auto avail = schedule.findAvailableTours("2026-06-15");
    CHECK(avail.size() == 2);
    CHECK(avail[0].tourId() == "T-3");
    CHECK(avail[1].tourId() == "T-4");
}

TEST_CASE("InsurancePolicy: covered exhibits, valuation and sufficiency", "[exhibitions][InsurancePolicy]") {
    InsurancePolicy policy("POL-1", "BelGosStrakh", Money(300000.0), Money(5000.0));
    CHECK(policy.policyNumber() == "POL-1");
    CHECK(policy.providerName() == "BelGosStrakh");
    CHECK(policy.coverageLimit().amount() == Catch::Approx(300000.0));
    CHECK(policy.premium().amount() == Catch::Approx(5000.0));

    auto ex1 = makeExhibitionExhibit("EX-1", "Painting 1", 100000.0);
    auto ex2 = makeExhibitionExhibit("EX-2", "Painting 2", 200000.0);
    auto ex3 = makeExhibitionExhibit("EX-3", "Uncovered", 50000.0);

    policy.addCoveredExhibit(*ex1);
    policy.addCoveredExhibit(*ex1);
    policy.addCoveredExhibit(*ex2);
    CHECK(policy.coveredExhibitIds().size() == 2);

    std::vector<std::shared_ptr<Exhibit>> registry{nullptr, ex1, ex2, ex3};
    // Insurance value is 1.25x estimatedValue: 125000 + 250000 = 375000.
    Money insuredTotal = policy.calculateTotalInsuredValue(registry);
    CHECK(insuredTotal.amount() == Catch::Approx(375000.0));
    CHECK_FALSE(policy.checkCoverageSufficiency(insuredTotal));
    CHECK(policy.checkCoverageSufficiency(Money(300000.0)));
}

TEST_CASE("PartnerMuseum and LoanAgreement: trust rating, approval, termination and overdue",
          "[exhibitions][LoanAgreement]") {
    Address addr("Russia", "Saint Petersburg", "Dvortsovaya", "2", "190000");
    ContactInfo contact("loans@hermitage.ru", "+78127109079");

    PartnerMuseum lowTrust("PM-LOW", "Small Gallery", addr, contact, 0);
    CHECK(lowTrust.trustRating() == 1);
    CHECK_FALSE(lowTrust.isTrustedPartner());
    lowTrust.updateTrustRating(15);
    CHECK(lowTrust.trustRating() == 10);
    CHECK(lowTrust.isTrustedPartner());

    PartnerMuseum partner("PM-1", "Hermitage", addr, contact, 9);
    CHECK(partner.institutionId() == "PM-1");
    CHECK(partner.name() == "Hermitage");
    CHECK(partner.address().city() == "Saint Petersburg");
    CHECK(partner.contact().email() == "loans@hermitage.ru");
    CHECK(partner.isTrustedPartner());
    CHECK(partner.formatPartnerProfile() == "Hermitage (Saint Petersburg) | Trust: 9/10");

    auto ex = makeExhibitionExhibit("EX-1", "Masterpiece", 100000.0, true);
    // Required insurance = 125000 RUB.
    PartnerMuseum untrusted("PM-BAD", "Unverified", addr, contact, 4);
    LoanAgreement badPartnerLoan("L-1", "EX-1", untrusted, true, "2026-01-01", "2026-06-01", Money(150000.0));
    CHECK_THROWS_AS(badPartnerLoan.approveAgreement(*ex), LoanAgreementException);

    LoanAgreement lowInsuranceLoan("L-2", "EX-1", partner, true, "2026-01-01", "2026-06-01", Money(120000.0));
    CHECK_FALSE(lowInsuranceLoan.verifyInsuranceCoverage(*ex));
    CHECK_THROWS_AS(lowInsuranceLoan.approveAgreement(*ex), LoanAgreementException);
    CHECK_THROWS_AS(lowInsuranceLoan.terminateLoan(*ex), LoanAgreementException);

    LoanAgreement outgoing("L-3", "EX-1", partner, true, "2026-01-01", "2026-06-01", Money(125000.0));
    CHECK(outgoing.agreementId() == "L-3");
    CHECK(outgoing.exhibitId() == "EX-1");
    CHECK(outgoing.partner().name() == "Hermitage");
    CHECK(outgoing.isOutgoing());
    CHECK(outgoing.startDate() == "2026-01-01");
    CHECK(outgoing.endDate() == "2026-06-01");
    CHECK(outgoing.insuredAmount().amount() == Catch::Approx(125000.0));
    CHECK_FALSE(outgoing.isApproved());
    CHECK_FALSE(outgoing.isOverdue("2026-07-01"));

    outgoing.approveAgreement(*ex);
    CHECK(outgoing.isApproved());
    CHECK(ex->status() == ExhibitStatus::OnLoan);
    CHECK_FALSE(outgoing.isOverdue("2026-06-01"));
    CHECK(outgoing.isOverdue("2026-06-02"));

    outgoing.terminateLoan(*ex);
    CHECK_FALSE(outgoing.isApproved());

    auto exIncoming = makeExhibitionExhibit("EX-2", "Guest Painting", 80000.0, true);
    LoanAgreement incoming("L-4", "EX-2", partner, false, "2026-02-01", "2026-05-01", Money(100000.0));
    incoming.approveAgreement(*exIncoming);
    CHECK(incoming.isApproved());
    CHECK(exIncoming->status() == ExhibitStatus::InStorage);
    incoming.terminateLoan(*exIncoming);
    CHECK_FALSE(incoming.isApproved());
}
