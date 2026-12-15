#include <catch2/catch_approx.hpp>
#include <catch2/catch_test_macros.hpp>

#include "exceptions/climate_violation_exception.hpp"
#include "exceptions/exhibit_not_found_exception.hpp"
#include "exceptions/hall_capacity_exceeded_exception.hpp"
#include "exceptions/restoration_exception.hpp"
#include "exhibits/exhibit.hpp"
#include "facilities/climate_reading.hpp"
#include "facilities/climate_sensor.hpp"
#include "facilities/display_case.hpp"
#include "facilities/exhibition_hall.hpp"
#include "facilities/restoration_lab.hpp"
#include "facilities/restoration_task.hpp"
#include "facilities/storage_rack.hpp"
#include "facilities/storage_vault.hpp"

using namespace museum;

namespace {

Exhibit makeFacilityExhibit(const std::string& id, double weightKg = 10.0,
                            Dimensions dims = Dimensions(40.0, 50.0, 20.0, 10.0),
                            int conditionScore = 9, bool needsRestoration = false) {
    Dimensions finalDims(dims.widthCm(), dims.heightCm(), dims.depthCm(), weightKg);
    return Exhibit(
        id,
        "Exhibit " + id,
        1900,
        Money(50000.0),
        finalDims,
        Material("Canvas", 2, 20.0, 50.0),
        HistoricalPeriod("Modern", 1850, 1950, "Europe"),
        Author("Author", 1860, 1920, "European", ""),
        ProvenanceRecord("2020-01-01", "Donor", "Donation", true, "DOC-" + id),
        ConditionReport("2026-01-01", "Inspector", conditionScore, "Initial", needsRestoration));
}

} // namespace

TEST_CASE("ClimateReading: range check, deviation score and formatting", "[facilities][ClimateReading]") {
    ClimateReading def;
    CHECK(def.timestamp().empty());
    CHECK(def.temperatureC() == Catch::Approx(20.0));
    CHECK(def.humidityPct() == Catch::Approx(50.0));
    CHECK(def.luxLevel() == Catch::Approx(150.0));

    ClimateReading reading("2026-12-03T10:00", 21.5, 48.0, 120.0);
    CHECK(reading.timestamp() == "2026-12-03T10:00");
    CHECK(reading.temperatureC() == Catch::Approx(21.5));
    CHECK(reading.humidityPct() == Catch::Approx(48.0));
    CHECK(reading.luxLevel() == Catch::Approx(120.0));

    CHECK(reading.isWithinRange(18.0, 22.0, 45.0, 55.0));
    CHECK(reading.isWithinRange(21.5, 22.0, 48.0, 55.0));
    CHECK_FALSE(reading.isWithinRange(22.0, 24.0, 45.0, 55.0));
    CHECK_FALSE(reading.isWithinRange(18.0, 21.0, 45.0, 55.0));
    CHECK_FALSE(reading.isWithinRange(18.0, 22.0, 49.0, 55.0));
    CHECK_FALSE(reading.isWithinRange(18.0, 22.0, 45.0, 47.0));

    CHECK(reading.calculateDeviationScore(20.0, 50.0) == Catch::Approx(3.5));
    CHECK(reading.formatTelemetry() == "[2026-12-03T10:00] T=21.5C, H=48%, L=120lx");
}

TEST_CASE("ClimateSensor: recording readings, anomalies and calibration", "[facilities][ClimateSensor]") {
    ClimateSensor defSensor;
    CHECK(defSensor.sensorId().empty());
    CHECK_FALSE(defSensor.detectAnomaly());

    ClimateSensor sensor("SENS-1", "Hall A", 18.0, 22.0, 45.0, 55.0);
    CHECK(sensor.sensorId() == "SENS-1");
    CHECK(sensor.zoneName() == "Hall A");

    ClimateReading okReading("10:00", 20.0, 50.0, 100.0);
    sensor.recordReading(okReading);
    CHECK_FALSE(sensor.detectAnomaly());
    CHECK(sensor.lastReading().timestamp() == "10:00");

    ClimateReading badReading("11:00", 26.0, 62.0, 100.0);
    CHECK_THROWS_AS(sensor.recordReading(badReading), ClimateViolationException);
    CHECK(sensor.detectAnomaly());
    CHECK(sensor.lastReading().timestamp() == "11:00");

    CHECK_THROWS_AS(sensor.calibrateThresholds(22.0, 22.0, 40.0, 60.0), ClimateViolationException);
    CHECK_THROWS_AS(sensor.calibrateThresholds(25.0, 20.0, 40.0, 60.0), ClimateViolationException);
    CHECK_THROWS_AS(sensor.calibrateThresholds(18.0, 24.0, 55.0, 55.0), ClimateViolationException);
    CHECK_THROWS_AS(sensor.calibrateThresholds(18.0, 24.0, 60.0, 50.0), ClimateViolationException);

    sensor.calibrateThresholds(18.0, 27.0, 40.0, 65.0);
    CHECK_FALSE(sensor.detectAnomaly());
}

TEST_CASE("DisplayCase: fit checks, placement and clearing", "[facilities][DisplayCase]") {
    DisplayCase defCase;
    CHECK(defCase.hasUvGlass());
    CHECK(defCase.isClimateSealed());
    CHECK(defCase.occupiedByExhibitId().empty());

    DisplayCase glassCase("CASE-1", true, true, Dimensions(60.0, 60.0, 40.0, 25.0));
    CHECK(glassCase.caseId() == "CASE-1");
    CHECK(glassCase.hasUvGlass());
    CHECK(glassCase.isClimateSealed());

    Exhibit small = makeFacilityExhibit("EX-S", 10.0, Dimensions(40.0, 50.0, 20.0, 10.0));
    Exhibit large = makeFacilityExhibit("EX-L", 10.0, Dimensions(80.0, 50.0, 20.0, 10.0));

    CHECK(glassCase.canFitExhibit(small));
    CHECK_FALSE(glassCase.canFitExhibit(large));
    CHECK_THROWS_AS(glassCase.placeExhibit(large), HallCapacityExceededException);

    glassCase.placeExhibit(small);
    CHECK(glassCase.occupiedByExhibitId() == "EX-S");
    CHECK_FALSE(glassCase.canFitExhibit(small));
    CHECK_THROWS_AS(glassCase.placeExhibit(small), HallCapacityExceededException);

    glassCase.clearCase();
    CHECK(glassCase.occupiedByExhibitId().empty());
    CHECK(glassCase.canFitExhibit(small));
}

TEST_CASE("ExhibitionHall: display cases, capacity, climate checks and exhibit lifecycle", "[facilities][ExhibitionHall]") {
    ClimateSensor sensor("S-H1", "Main Hall", 18.0, 22.0, 45.0, 55.0);
    ExhibitionHall hall("H-1", "Impressionism", 2, 1, sensor);

    CHECK(hall.hallId() == "H-1");
    CHECK(hall.name() == "Impressionism");
    CHECK(hall.floorNumber() == 2);
    CHECK(hall.maxCapacity() == 1);
    CHECK(hall.hasAvailableSpace());
    CHECK(hall.checkClimateCompliance());
    CHECK(hall.sensor().sensorId() == "S-H1");

    hall.addDisplayCase(DisplayCase("C-1", true, true, Dimensions(100.0, 100.0, 100.0, 50.0)));
    CHECK(hall.displayCases().size() == 1);

    Exhibit ex1 = makeFacilityExhibit("EX-1");
    Exhibit ex2 = makeFacilityExhibit("EX-2");

    hall.addExhibit(ex1);
    CHECK(ex1.status() == ExhibitStatus::OnDisplay);
    CHECK(hall.currentExhibitIds().size() == 1);
    CHECK_FALSE(hall.hasAvailableSpace());
    CHECK_THROWS_AS(hall.addExhibit(ex2), HallCapacityExceededException);

    CHECK_THROWS_AS(hall.removeExhibit("MISSING"), ExhibitNotFoundException);
    hall.removeExhibit("EX-1");
    CHECK(hall.currentExhibitIds().empty());
    CHECK(hall.hasAvailableSpace());

    ClimateSensor badSensor("S-BAD", "Hot Hall", 18.0, 22.0, 45.0, 55.0);
    CHECK_THROWS_AS(badSensor.recordReading(ClimateReading("12:00", 28.0, 50.0, 100.0)), ClimateViolationException);
    ExhibitionHall badHall("H-2", "Hot Hall", 1, 5, badSensor);
    CHECK_FALSE(badHall.checkClimateCompliance());
    CHECK_THROWS_AS(badHall.addExhibit(ex2), ClimateViolationException);
}

TEST_CASE("RestorationTask and RestorationLab: workflow, errors and cost accounting", "[facilities][RestorationLab]") {
    Exhibit ex1 = makeFacilityExhibit("EX-1", 10.0, Dimensions(40.0, 50.0, 20.0, 10.0), 4, true);
    Exhibit ex2 = makeFacilityExhibit("EX-2", 10.0, Dimensions(40.0, 50.0, 20.0, 10.0), 5, true);
    Exhibit wrong = makeFacilityExhibit("EX-WRONG");

    RestorationTask task1("T-1", "EX-1", "Restorer A", "Clean canvas", 9, Money(10000.0));
    CHECK(task1.taskId() == "T-1");
    CHECK(task1.exhibitId() == "EX-1");
    CHECK(task1.restorerName() == "Restorer A");
    CHECK(task1.description() == "Clean canvas");
    CHECK(task1.targetConditionScore() == 9);
    CHECK_FALSE(task1.isCompleted());
    CHECK(task1.cost().amount() == Catch::Approx(10000.0));

    CHECK_THROWS_AS(task1.startTask(wrong), RestorationException);
    CHECK_THROWS_AS(task1.completeTask(wrong), RestorationException);
    CHECK_THROWS_AS(task1.estimateBudget(0.0), RestorationException);
    CHECK_THROWS_AS(task1.estimateBudget(-1.5), RestorationException);
    CHECK(task1.estimateBudget(1.5).amount() == Catch::Approx(15000.0));

    RestorationLab lab("LAB-1", 1);
    CHECK(lab.labId() == "LAB-1");
    CHECK(lab.maxConcurrentTasks() == 1);
    CHECK(lab.hasCapacity());

    lab.submitTask(task1, ex1);
    CHECK(ex1.status() == ExhibitStatus::InRestoration);
    CHECK(lab.activeTasks().size() == 1);
    CHECK_FALSE(lab.hasCapacity());

    RestorationTask task2("T-2", "EX-2", "Restorer B", "Stabilize", 8, Money(5000.0));
    CHECK_THROWS_AS(lab.submitTask(task2, ex2), RestorationException);
    CHECK_THROWS_AS(lab.finishTask("UNKNOWN", ex1), RestorationException);

    lab.finishTask("T-1", ex1);
    CHECK(lab.activeTasks().empty());
    CHECK(lab.completedTasks().size() == 1);
    CHECK(lab.completedTasks().front().isCompleted());
    CHECK(ex1.status() == ExhibitStatus::InStorage);
    CHECK(ex1.condition().scoreOutOf10() == 9);
    CHECK_FALSE(ex1.condition().needsRestoration());
    CHECK(lab.hasCapacity());

    lab.submitTask(task2, ex2);
    CHECK(lab.calculateTotalRestorationCost().amount() == Catch::Approx(15000.0));
}

TEST_CASE("StorageRack and StorageVault: allocation, release, capacity and climate audit", "[facilities][StorageVault]") {
    StorageRack rack1("R-1", "Z-A", 20.0);
    CHECK(rack1.rackId() == "R-1");
    CHECK(rack1.zoneCode() == "Z-A");
    CHECK(rack1.maxWeightKg() == Catch::Approx(20.0));
    CHECK(rack1.currentWeightKg() == Catch::Approx(0.0));

    Exhibit ex1 = makeFacilityExhibit("EX-1", 12.0);
    Exhibit ex2 = makeFacilityExhibit("EX-2", 12.0);
    ex1.assignToDisplay();

    CHECK(rack1.canStore(ex1));
    rack1.storeExhibit(ex1);
    CHECK(ex1.status() == ExhibitStatus::InStorage);
    CHECK(rack1.currentWeightKg() == Catch::Approx(12.0));
    CHECK(rack1.storedExhibitIds().size() == 1);
    CHECK_FALSE(rack1.canStore(ex2));
    CHECK_THROWS_AS(rack1.storeExhibit(ex2), HallCapacityExceededException);

    CHECK_THROWS_AS(rack1.releaseExhibit("NONE", 5.0), ExhibitNotFoundException);
    rack1.releaseExhibit("EX-1", 50.0);
    CHECK(rack1.currentWeightKg() == Catch::Approx(0.0));
    CHECK(rack1.storedExhibitIds().empty());

    ClimateSensor vaultSensor("S-V", "Vault", 16.0, 20.0, 40.0, 50.0);
    vaultSensor.recordReading(ClimateReading("09:00", 18.0, 45.0, 50.0));
    StorageVault vault("VAULT-1", 4, vaultSensor);
    CHECK(vault.vaultId() == "VAULT-1");
    CHECK(vault.securityClearance() == 4);
    CHECK(vault.sensor().sensorId() == "S-V");
    CHECK(vault.auditClimate());

    vault.addRack(StorageRack("R-1", "Z-1", 15.0));
    vault.addRack(StorageRack("R-2", "Z-2", 30.0));
    CHECK(vault.racks().size() == 2);

    CHECK(vault.allocateExhibit(ex1) == "R-1");
    CHECK(vault.allocateExhibit(ex2) == "R-2");

    Exhibit tooHeavy = makeFacilityExhibit("EX-HEAVY", 50.0);
    CHECK_THROWS_AS(vault.allocateExhibit(tooHeavy), HallCapacityExceededException);

    CHECK_THROWS_AS(vault.retrieveExhibit("MISSING", 10.0), ExhibitNotFoundException);
    vault.retrieveExhibit("EX-2", 12.0);
    CHECK(vault.racks()[1].storedExhibitIds().empty());

    ClimateSensor badVaultSensor("S-V2", "Vault 2", 16.0, 20.0, 40.0, 50.0);
    CHECK_THROWS_AS(badVaultSensor.recordReading(ClimateReading("09:05", 25.0, 60.0, 50.0)),
                    ClimateViolationException);
    StorageVault badVault("VAULT-2", 4, badVaultSensor);
    CHECK_FALSE(badVault.auditClimate());
}
