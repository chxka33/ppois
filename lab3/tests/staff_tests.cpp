#include <catch2/catch_approx.hpp>
#include <catch2/catch_test_macros.hpp>

#include "exceptions/restoration_exception.hpp"
#include "exceptions/security_breach_exception.hpp"
#include "exceptions/tour_schedule_conflict_exception.hpp"
#include "staff/archivist.hpp"
#include "staff/curator.hpp"
#include "staff/employee.hpp"
#include "staff/restorer.hpp"
#include "staff/security_guard.hpp"
#include "staff/staff_directory.hpp"
#include "staff/tour_guide.hpp"

using namespace museum;

namespace {

Exhibit makeStaffExhibit(const std::string& id, const Material& material, int score = 9,
                         bool needsRestoration = false, bool verifiedProv = true) {
    return Exhibit(
        id,
        "Work " + id,
        1880,
        Money(60000.0),
        Dimensions(50.0, 50.0, 10.0, 8.0),
        material,
        HistoricalPeriod("Modern", 1800, 1950, "Europe"),
        Author("Painter", 1840, 1910, "European", ""),
        ProvenanceRecord("2020-01-01", "Collector", "Gift", verifiedProv, verifiedProv ? "D-1" : ""),
        ConditionReport("2026-01-01", "Inspector", score, "Note", needsRestoration));
}

} // namespace

TEST_CASE("Employee: salary calculations, updates, deactivation and badge", "[staff][Employee]") {
    Employee defEmp;
    CHECK(defEmp.employeeId().empty());
    CHECK(defEmp.isActive());

    ContactInfo contact("emp@museum.by", "+375291112233");
    Employee emp("E-1", "Sergey Volkov", "Coordinator", contact, Money(2000.0));
    CHECK(emp.employeeId() == "E-1");
    CHECK(emp.fullName() == "Sergey Volkov");
    CHECK(emp.role() == "Coordinator");
    CHECK(emp.contact().email() == "emp@museum.by");
    CHECK(emp.monthlySalary().amount() == Catch::Approx(2000.0));
    CHECK(emp.calculateAnnualSalary().amount() == Catch::Approx(24000.0));
    CHECK(emp.formatBadge() == "[E-1] Sergey Volkov - Coordinator");

    emp.updateSalary(Money(2500.0));
    CHECK(emp.monthlySalary().amount() == Catch::Approx(2500.0));

    emp.deactivate();
    CHECK_FALSE(emp.isActive());
}

TEST_CASE("Archivist and Curator: cataloging, provenance verification and exhibition approval",
          "[staff][Archivist][Curator]") {
    ContactInfo contact("staff@museum.by", "+375291234567");

    Archivist archivist("A-1", "Maria Orlova", contact, Money(95000.0), "Rare Prints");
    CHECK(archivist.role() == "Archivist");
    CHECK(archivist.archiveSection() == "Rare Prints");
    CHECK(archivist.catalogedCount() == 0);

    Exhibit ex = makeStaffExhibit("EX-1", Material("Oil", 2, 20.0, 50.0), 8, false, true);
    archivist.catalogExhibit(ex);
    CHECK(archivist.catalogedCount() == 1);
    CHECK(archivist.logArchiveWork("EX-1") == "Archivist Maria Orlova (Rare Prints) processed EX-1");

    ProvenanceRecord prov("2019-05-01", "Estate", "Bequest", false, "");
    CHECK(archivist.verifyProvenance(prov, "ARC-2026"));
    CHECK(prov.isVerified());

    Curator curator("C-1", "Dmitry Sokolov", contact, Money(120000.0), "19th Century Art");
    CHECK(curator.role() == "Curator");
    CHECK(curator.specialization() == "19th Century Art");
    CHECK(curator.planExhibitionTheme("Autumn Salon") == "Autumn Salon (curated in 19th Century Art)");

    Exhibition exh("EXH-1", "Salon", "Art", "2026-01-01", "2026-12-31");
    curator.assignExhibition(exh);
    curator.assignExhibition(exh);
    CHECK(curator.managedExhibitionIds().size() == 1);

    CHECK(curator.approveExhibitForShow(ex));

    Exhibit lowScore = makeStaffExhibit("EX-2", Material("Oil", 2, 20.0, 50.0), 5, false, true);
    CHECK_FALSE(curator.approveExhibitForShow(lowScore));

    Exhibit damaged = makeStaffExhibit("EX-3", Material("Oil", 2, 20.0, 50.0), 8, true, true);
    CHECK_FALSE(curator.approveExhibitForShow(damaged));

    ex.markOnLoan();
    CHECK_FALSE(curator.approveExhibitForShow(ex));
}

TEST_CASE("Restorer: qualification checks and performing restorations", "[staff][Restorer]") {
    ContactInfo contact("restorer@museum.by", "+375291234567");
    Material canvas("Canvas", 2, 20.0, 50.0);
    Material glass("Glass", 5, 20.0, 50.0);
    Material wood("Wood", 2, 20.0, 50.0);

    Restorer juniorCanvas("R-1", "Pavel", contact, Money(90000.0), "Canvas", 2);
    CHECK(juniorCanvas.materialSpecialty() == "Canvas");
    CHECK(juniorCanvas.certificationLevel() == 2);
    CHECK(juniorCanvas.completedRestorations() == 0);
    CHECK(juniorCanvas.canRestoreMaterial(canvas));
    CHECK_FALSE(juniorCanvas.canRestoreMaterial(wood));
    CHECK_FALSE(juniorCanvas.canRestoreMaterial(glass));

    Restorer seniorUniversal("R-2", "Irina", contact, Money(115000.0), "Universal", 4);
    CHECK(seniorUniversal.canRestoreMaterial(glass));
    CHECK(seniorUniversal.canRestoreMaterial(wood));

    Exhibit glassExhibit = makeStaffExhibit("EX-G", glass, 4, true);
    RestorationTask task("T-1", "EX-G", "Pavel", "Fix glass", 9, Money(15000.0));
    CHECK_THROWS_AS(juniorCanvas.performRestoration(task, glassExhibit), RestorationException);

    seniorUniversal.performRestoration(task, glassExhibit);
    CHECK(seniorUniversal.completedRestorations() == 1);
    CHECK(task.isCompleted());
    CHECK(glassExhibit.status() == ExhibitStatus::InStorage);
    CHECK(glassExhibit.condition().scoreOutOf10() == 9);
}

TEST_CASE("SecurityGuard and TourGuide: clearances, alerts and tour eligibility", "[staff][SecurityGuard][TourGuide]") {
    ContactInfo contact("guard@museum.by", "+375291234567");
    SecurityGuard guard("G-1", "Viktor", contact, Money(90000.0), 3);
    CHECK(guard.clearanceLevel() == 3);

    SecurityZone publicZone("Z-1", "Lobby", 2);
    SecurityZone vaultZone("Z-2", "Vault", 5);
    CHECK(guard.hasClearanceFor(publicZone));
    CHECK_FALSE(guard.hasClearanceFor(vaultZone));

    CHECK_THROWS_AS(guard.assignZone(vaultZone), SecurityBreachException);
    guard.assignZone(publicZone);
    guard.assignZone(publicZone);
    CHECK(guard.assignedZoneIds().size() == 1);

    SecuritySystem sec("SEC-1");
    sec.registerZone(publicZone);
    guard.respondToAlert(sec, "Z-1", "Door sensor checked");
    CHECK(sec.auditLog().size() == 1);
    CHECK(sec.zones().front().incidentCount() == 1);

    TourGuide guide("TG-1", "Nadia", contact, Money(85000.0), {"RU", "EN"}, 2);
    CHECK(guide.spokenLanguages().size() == 2);
    CHECK(guide.maxDailyTours() == 2);
    CHECK(guide.speaksLanguage("EN"));
    CHECK_FALSE(guide.speaksLanguage("DE"));
    CHECK(guide.formatGuideBio() == "Nadia | Languages: 2");

    GuidedTour tour("T-1", "Evening Tour", "Nadia", TimeSlot("2026-12-03", 17, 19), "EXH-1", 1);
    CHECK(guide.canLeadTour(tour, 1));
    CHECK_FALSE(guide.canLeadTour(tour, 2));

    tour.registerVisitor(Visitor("V-1", "Alex", contact));
    CHECK_FALSE(guide.canLeadTour(tour, 0));

    guide.deactivate();
    GuidedTour openTour("T-2", "Morning Tour", "Nadia", TimeSlot("2026-12-03", 10, 12), "EXH-1", 5);
    CHECK_FALSE(guide.canLeadTour(openTour, 0));
}

TEST_CASE("StaffDirectory: hiring, dismissing, shift conflicts and payroll", "[staff][StaffDirectory]") {
    StaffDirectory directory("DIR-1");
    CHECK(directory.directoryId() == "DIR-1");

    ContactInfo contact("staff@museum.by", "+375291234567");
    Employee e1("E-1", "Alice", "Curator", contact, Money(100000.0));
    Employee e2("E-2", "Bob", "Guard", contact, Money(80000.0));
    directory.hireEmployee(e1);
    directory.hireEmployee(e2);
    CHECK(directory.employees().size() == 2);
    CHECK(directory.calculateMonthlyPayroll().amount() == Catch::Approx(180000.0));

    TimeSlot s1("2026-12-03", 9, 13);
    TimeSlot sOverlap("2026-12-03", 12, 16);
    TimeSlot sEvening("2026-12-03", 13, 17);

    directory.assignShift("E-1", s1);
    directory.assignShift("E-1", sEvening);
    directory.assignShift("E-2", sOverlap);
    CHECK(directory.shiftAssignments().size() == 3);
    CHECK_THROWS_AS(directory.assignShift("E-1", sOverlap), TourScheduleConflictException);

    directory.dismissEmployee("E-2");
    CHECK_FALSE(directory.employees()[1].isActive());
    CHECK(directory.calculateMonthlyPayroll().amount() == Catch::Approx(100000.0));
    CHECK_THROWS_AS(directory.dismissEmployee("UNKNOWN"), SecurityBreachException);
}
