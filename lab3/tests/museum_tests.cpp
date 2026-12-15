#include <catch2/catch_approx.hpp>
#include <catch2/catch_test_macros.hpp>

#include <memory>

#include "exceptions/climate_violation_exception.hpp"
#include "exceptions/exhibit_not_found_exception.hpp"
#include "exceptions/hall_capacity_exceeded_exception.hpp"
#include "exceptions/invalid_exhibit_data_exception.hpp"
#include "exceptions/invalid_ticket_exception.hpp"
#include "exceptions/security_breach_exception.hpp"
#include "museum/analytics_report.hpp"
#include "museum/audit_log_entry.hpp"
#include "museum/inventory_audit.hpp"
#include "museum/museum.hpp"
#include "museum/security_system.hpp"
#include "museum/security_zone.hpp"

using namespace museum;

namespace {

std::shared_ptr<Exhibit> makeMuseumExhibit(const std::string& id, int score = 9, bool verified = true) {
    return std::make_shared<Exhibit>(
        id,
        "Artwork " + id,
        1900,
        Money(100000.0),
        Dimensions(60.0, 80.0, 10.0, 12.0),
        Material("Oil on canvas", 2, 20.0, 50.0),
        HistoricalPeriod("Modern", 1850, 1950, "Europe"),
        Author("Author", 1860, 1920, "Belarusian", ""),
        ProvenanceRecord("2020-01-01", "Estate", "Donation", verified, verified ? "DOC-" + id : ""),
        ConditionReport("2026-01-01", "Inspector", score, "Good", score <= 5));
}

Museum makeTestMuseum() {
    Address addr("Belarus", "Minsk", "Lenina", "20", "220030");
    ClimateSensor vaultSensor("SENS-V", "Vault", 16.0, 20.0, 40.0, 50.0);
    StorageVault vault("V-1", 4, vaultSensor);
    vault.addRack(StorageRack("R-1", "Z-1", 200.0));

    SecuritySystem security("SEC-1");
    security.registerZone(SecurityZone("Z-MAIN", "Main Floor", 1));
    security.registerZone(SecurityZone("Z-VAULT", "Vault", 4));

    RestorationLab lab("LAB-1", 3);
    TicketOffice office("OFF-1", Money(500.0));
    TourSchedule schedule("SCH-1");
    StaffDirectory staff("DIR-1");
    BudgetAccount budget("ACC-1", "Main", Money(250000.0));
    MuseumShop shop("SHOP-1");

    return Museum("National Art Museum", addr, vault, security, lab, office, schedule, staff, budget, shop);
}

} // namespace

TEST_CASE("AuditLogEntry and SecurityZone and SecuritySystem: access, alarms and lockdowns",
          "[museum][SecuritySystem]") {
    AuditLogEntry entry("2026-12-03T10:00", "Guard", "ALARM_TRIGGERED", "Zone Z-1");
    CHECK(entry.timestamp() == "2026-12-03T10:00");
    CHECK(entry.actorName() == "Guard");
    CHECK(entry.action() == "ALARM_TRIGGERED");
    CHECK(entry.details() == "Zone Z-1");
    CHECK(entry.matchesActor("Guard"));
    CHECK_FALSE(entry.matchesActor("Admin"));
    CHECK(entry.isSecurityRelated());
    CHECK(entry.formatEntry() == "[2026-12-03T10:00] Guard: ALARM_TRIGGERED - Zone Z-1");

    AuditLogEntry routine("2026-12-03T10:05", "Staff", "EXHIBIT_MOVED", "To Hall 1");
    CHECK_FALSE(routine.isSecurityRelated());

    SecurityZone zone("Z-1", "Main Hall", 3);
    CHECK(zone.zoneId() == "Z-1");
    CHECK(zone.name() == "Main Hall");
    CHECK(zone.accessLevel() == 3);
    CHECK(zone.isAlarmArmed());
    CHECK(zone.incidentCount() == 0);

    CHECK_THROWS_AS(zone.disarmZone(2), SecurityBreachException);
    zone.disarmZone(3);
    CHECK_FALSE(zone.isAlarmArmed());
    zone.armZone();
    CHECK(zone.isAlarmArmed());
    zone.triggerAlarm();
    CHECK(zone.incidentCount() == 1);

    SecuritySystem sys("SEC-MAIN");
    CHECK(sys.systemId() == "SEC-MAIN");
    CHECK_FALSE(sys.isLockdownActive());
    sys.registerZone(zone);

    CHECK(sys.performAccessCheck("Z-1", 3, "Curator"));
    CHECK_FALSE(sys.performAccessCheck("Z-1", 1, "Guest"));
    CHECK_THROWS_AS(sys.performAccessCheck("MISSING", 5, "Admin"), SecurityBreachException);

    sys.recordIncident("Z-1", "Motion after hours");
    CHECK(sys.zones().front().incidentCount() == 2);
    CHECK_THROWS_AS(sys.recordIncident("MISSING", "Test"), SecurityBreachException);

    sys.activateLockdown("Perimeter breach");
    CHECK(sys.isLockdownActive());
    CHECK_FALSE(sys.performAccessCheck("Z-1", 5, "Director"));
    CHECK_THROWS_AS(sys.liftLockdown(4), SecurityBreachException);

    sys.liftLockdown(5);
    CHECK_FALSE(sys.isLockdownActive());
    CHECK(sys.auditLog().size() == 6);
    CHECK(sys.auditLog().back().isSecurityRelated());
}

TEST_CASE("InventoryAudit: exhibit verification, missing items and discrepancy rate", "[museum][InventoryAudit]") {
    InventoryAudit emptyAudit("AUD-0", "2026-12-03", "Archivist", {});
    CHECK(emptyAudit.calculateDiscrepancyRate() == Catch::Approx(0.0));

    InventoryAudit audit("AUD-1", "2026-12-03", "Maria", {"EX-1", "EX-2", "EX-3", "EX-4"});
    CHECK(audit.auditId() == "AUD-1");
    CHECK(audit.auditDate() == "2026-12-03");
    CHECK(audit.auditorName() == "Maria");
    CHECK(audit.expectedIds().size() == 4);

    auto ex1 = makeMuseumExhibit("EX-1");
    auto ex2 = makeMuseumExhibit("EX-2");
    audit.verifyExhibit(*ex1);
    audit.verifyExhibit(*ex1);
    audit.verifyExhibit(*ex2);
    CHECK(audit.verifiedIds().size() == 2);

    audit.finalizeAudit();
    CHECK(audit.missingIds().size() == 2);
    CHECK(audit.missingIds()[0] == "EX-3");
    CHECK(audit.missingIds()[1] == "EX-4");
    CHECK(audit.calculateDiscrepancyRate() == Catch::Approx(50.0));
}

TEST_CASE("AnalyticsReport: income aggregation, rating averages and summary", "[museum][AnalyticsReport]") {
    AnalyticsReport report("REP-1", 120, Money(50000.0), Money(15000.0), Money(1000.0, "USD", 90.0));
    CHECK(report.reportId() == "REP-1");
    CHECK(report.totalVisitors() == 120);
    CHECK(report.ticketRevenue().amount() == Catch::Approx(50000.0));
    CHECK(report.shopRevenue().amount() == Catch::Approx(15000.0));
    CHECK(report.donationsTotal().amount() == Catch::Approx(1000.0));
    CHECK(report.calculateTotalIncome().amount() == Catch::Approx(155000.0));

    report.updateAverageRating({});
    CHECK(report.averageRating() == Catch::Approx(0.0));

    std::vector<VisitorFeedback> feedbacks{
        VisitorFeedback("F-1", "V-1", "EXH-1", 5, "Great"),
        VisitorFeedback("F-2", "V-2", "EXH-1", 4, "Nice"),
    };
    report.updateAverageRating(feedbacks);
    CHECK(report.averageRating() == Catch::Approx(4.5));

    std::string summary = report.generateExecutiveSummary();
    CHECK(summary.find("Report REP-1") != std::string::npos);
    CHECK(summary.find("Visitors: 120") != std::string::npos);
    CHECK(summary.find("155000") != std::string::npos);
    CHECK(summary.find("4.5") != std::string::npos);
}

TEST_CASE("Museum facade: end-to-end operations and error handling", "[museum][Museum]") {
    Museum museum = makeTestMuseum();
    CHECK(museum.name() == "National Art Museum");
    CHECK(museum.address().city() == "Minsk");
    CHECK(museum.vault().vaultId() == "V-1");
    CHECK(museum.security().zones().size() == 2);
    CHECK(museum.staff().directoryId() == "DIR-1");

    ExhibitionHall hall1("H-1", "Hall 1", 1, 10, ClimateSensor("S-1", "Hall 1", 18.0, 22.0, 45.0, 55.0));
    museum.addHall(hall1);
    CHECK(museum.halls().size() == 1);

    CHECK_THROWS_AS(museum.registerExhibit(nullptr), InvalidExhibitDataException);
    auto ex1 = makeMuseumExhibit("EX-1", 9, true);
    auto ex2 = makeMuseumExhibit("EX-2", 4, true);
    museum.registerExhibit(ex1);
    museum.registerExhibit(ex2);
    CHECK(museum.exhibits().size() == 2);
    CHECK_THROWS_AS(museum.findExhibit("MISSING"), ExhibitNotFoundException);

    museum.placeExhibitInHall("EX-1", "H-1");
    CHECK(ex1->status() == ExhibitStatus::OnDisplay);
    CHECK_THROWS_AS(museum.placeExhibitInHall("EX-1", "NO-HALL"), HallCapacityExceededException);

    Exhibition exh("EXH-1", "Belarusian Heritage", "History", "2026-01-01", "2026-12-31");
    exh.assignHall(hall1);
    museum.openNewExhibition(exh);
    CHECK(museum.exhibitions().size() == 1);
    CHECK(museum.exhibitions().front().isActive());

    Visitor visitor("V-1", "Anna", ContactInfo("anna@mail.by", "+375291234567"));
    visitor.linkMembership(MembershipCard("MC-1", "Gold", 20.0, 2027, true));
    CHECK_THROWS_AS(museum.sellVisitorTicket(visitor, "MISSING-EXH", "2026-12-03", 2026), InvalidTicketException);

    Ticket ticket = museum.sellVisitorTicket(visitor, "EXH-1", "2026-12-03", 2026);
    CHECK(ticket.price().amount() == Catch::Approx(400.0));
    CHECK(visitor.hasVisited("EXH-1"));
    CHECK(museum.ticketOffice().soldTickets().size() == 1);
    CHECK(museum.budget().balance().amount() == Catch::Approx(250400.0));

    GuidedTour tour("T-1", "Evening Highlights", "Nadia", TimeSlot("2026-12-03", 14, 16), "EXH-1", 10);
    museum.scheduleVisitorTour(tour, visitor);
    CHECK(museum.tourSchedule().tours().size() == 1);
    CHECK(museum.tourSchedule().tours().front().registeredVisitorIds().size() == 1);

    museum.requestRestoration("RES-1", "EX-2", "Master", "Restore canvas", 9, Money(15000.0));
    CHECK(ex2->status() == ExhibitStatus::InRestoration);
    CHECK(museum.restorationLab().activeTasks().size() == 1);
    CHECK(museum.budget().balance().amount() == Catch::Approx(235400.0));

    PartnerMuseum partner("PM-1", "Louvre", Address("France", "Paris", "Rivoli", "1", "75001"),
                          ContactInfo("loans@louvre.fr", "+33140205050"), 10);
    LoanAgreement loan("LOAN-1", "EX-1", partner, true, "2026-12-01", "2027-03-01", Money(125000.0));
    museum.processLoan(loan);
    CHECK(ex1->status() == ExhibitStatus::OnLoan);
    CHECK(museum.loans().size() == 1);

    museum.shop().addProduct(SouvenirItem("SKU-1", "Album", Money(1000.0), 5));
    museum.shop().purchaseItem("SKU-1", 2);

    museum.addDonation(Donation("DON-1", "Sponsor", Money(10000.0), "Education", "2026-12-03"));
    CHECK(museum.budget().balance().amount() == Catch::Approx(245400.0));

    museum.addFeedback(VisitorFeedback("FB-1", "V-1", "EXH-1", 5, "Awesome"));
    CHECK(museum.feedbacks().size() == 1);

    AnalyticsReport report = museum.generateAnalyticsReport("REP-FINAL");
    CHECK(report.totalVisitors() == 1);
    CHECK(report.ticketRevenue().amount() == Catch::Approx(400.0));
    CHECK(report.shopRevenue().amount() == Catch::Approx(2000.0));
    CHECK(report.donationsTotal().amount() == Catch::Approx(10000.0));
    CHECK(report.calculateTotalIncome().amount() == Catch::Approx(12400.0));
    CHECK(report.averageRating() == Catch::Approx(5.0));
}
