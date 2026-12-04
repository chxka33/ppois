#include <catch2/catch_approx.hpp>
#include <catch2/catch_test_macros.hpp>

#include "exceptions/exhibit_unavailable_exception.hpp"
#include "exceptions/invalid_exhibit_data_exception.hpp"
#include "exhibits/artifact.hpp"
#include "exhibits/author.hpp"
#include "exhibits/condition_report.hpp"
#include "exhibits/exhibit.hpp"
#include "exhibits/historical_period.hpp"
#include "exhibits/material.hpp"
#include "exhibits/painting.hpp"
#include "exhibits/provenance_record.hpp"
#include "exhibits/sculpture.hpp"

using namespace museum;

namespace {

Exhibit makeSampleExhibit(const std::string& id = "EX-001", int conditionScore = 9,
                          bool verifiedProvenance = true) {
    return Exhibit(
        id,
        "Starlight Study",
        1890,
        Money(100000.0, "RUB", 1.0),
        Dimensions(80.0, 60.0, 10.0, 12.0),
        Material("Oil on canvas", 2, 20.0, 50.0),
        HistoricalPeriod("Modern Era", 1800, 1950, "Europe"),
        Author("Ivan Petrov", 1850, 1920, "Belarusian", "Landscape painter"),
        ProvenanceRecord("2020-05-10", "Private Collector", "Purchase", verifiedProvenance,
                         verifiedProvenance ? "DOC-100" : ""),
        ConditionReport("2026-01-15", "Anna K.", conditionScore, "Good state", false));
}

} // namespace

TEST_CASE("Author: lifespan, contemporaneity and attribution formatting", "[exhibits][Author]") {
    Author emptyAuthor;
    CHECK(emptyAuthor.fullName().empty());
    CHECK(emptyAuthor.birthYear() == 0);
    CHECK(emptyAuthor.deathYear() == 0);
    CHECK(emptyAuthor.calculateLifespan() == 0);
    CHECK(emptyAuthor.isContemporary(2026));

    Author historic("Marc Chagall", 1887, 1985, "Belarusian", "Modernist painter");
    CHECK(historic.fullName() == "Marc Chagall");
    CHECK(historic.birthYear() == 1887);
    CHECK(historic.deathYear() == 1985);
    CHECK(historic.nationality() == "Belarusian");
    CHECK(historic.biographySummary() == "Modernist painter");
    CHECK(historic.calculateLifespan() == 98);
    CHECK(historic.isContemporary(2026));
    CHECK_FALSE(historic.isContemporary(2086));
    CHECK(historic.formatAttribution() == "Marc Chagall (1887-1985, Belarusian)");

    Author living("Elena Ivanova", 1975, 0, "Belarusian", "Sculptor");
    CHECK(living.calculateLifespan() == 0);
    CHECK(living.isContemporary(2026));
    CHECK(living.formatAttribution() == "Elena Ivanova (b. 1975, Belarusian)");

    Author invalidYears("Test", 1950, 1940, "Unknown", "");
    CHECK(invalidYears.calculateLifespan() == 0);
}

TEST_CASE("HistoricalPeriod: validation, span, year containment and antiquity", "[exhibits][HistoricalPeriod]") {
    HistoricalPeriod defaultPeriod;
    CHECK(defaultPeriod.name().empty());
    CHECK(defaultPeriod.startYear() == 0);
    CHECK(defaultPeriod.endYear() == 0);
    CHECK(defaultPeriod.region().empty());
    CHECK(defaultPeriod.isAncient());

    CHECK_THROWS_AS(HistoricalPeriod("Invalid", 1500, 1400, "Europe"), InvalidExhibitDataException);

    HistoricalPeriod antiquity("Classical Antiquity", -500, 500, "Mediterranean");
    CHECK(antiquity.name() == "Classical Antiquity");
    CHECK(antiquity.startYear() == -500);
    CHECK(antiquity.endYear() == 500);
    CHECK(antiquity.region() == "Mediterranean");
    CHECK(antiquity.calculateSpanYears() == 1000);
    CHECK(antiquity.isAncient());
    CHECK(antiquity.containsYear(-500));
    CHECK(antiquity.containsYear(0));
    CHECK(antiquity.containsYear(500));
    CHECK_FALSE(antiquity.containsYear(-501));
    CHECK_FALSE(antiquity.containsYear(501));

    HistoricalPeriod renaissance("Renaissance", 1400, 1600, "Italy");
    CHECK_FALSE(renaissance.isAncient());
    CHECK(renaissance.calculateSpanYears() == 200);
}

TEST_CASE("Material: fragility clamping, humidity sensitivity and condition matching", "[exhibits][Material]") {
    Material defaultMat;
    CHECK(defaultMat.name().empty());
    CHECK(defaultMat.fragilityLevel() == 1);
    CHECK(defaultMat.idealTempC() == Catch::Approx(20.0));
    CHECK(defaultMat.idealHumidityPct() == Catch::Approx(50.0));
    CHECK_FALSE(defaultMat.isSensitiveToHumidity());
    CHECK_FALSE(defaultMat.requiresSpecialHandling());

    Material clampedLow("Granite", 0, 19.0, 55.0);
    CHECK(clampedLow.fragilityLevel() == 1);
    CHECK_FALSE(clampedLow.isSensitiveToHumidity());
    CHECK_FALSE(clampedLow.requiresSpecialHandling());

    Material clampedHigh("Papyrus", 9, 20.0, 50.0);
    CHECK(clampedHigh.name() == "Papyrus");
    CHECK(clampedHigh.fragilityLevel() == 5);
    CHECK(clampedHigh.isSensitiveToHumidity());
    CHECK(clampedHigh.requiresSpecialHandling());

    Material lowHumidity("Parchment", 2, 20.0, 45.0);
    CHECK(lowHumidity.isSensitiveToHumidity());
    CHECK_FALSE(lowHumidity.requiresSpecialHandling());

    CHECK(lowHumidity.matchesConditions(23.0, 48.0));
    CHECK(lowHumidity.matchesConditions(17.0, 42.0));
    CHECK_FALSE(lowHumidity.matchesConditions(23.1, 45.0));
    CHECK_FALSE(lowHumidity.matchesConditions(20.0, 49.0));
    CHECK(lowHumidity.matchesConditions(24.0, 49.0, 5.0));
}

TEST_CASE("ConditionReport: scoring, urgency, degradation and approval", "[exhibits][ConditionReport]") {
    ConditionReport defaultReport;
    CHECK(defaultReport.scoreOutOf10() == 10);
    CHECK_FALSE(defaultReport.needsRestoration());
    CHECK(defaultReport.evaluateUrgency() == "NORMAL");

    ConditionReport critical("2026-01-01", "Inspector", 0, "Severe crack", false);
    CHECK(critical.scoreOutOf10() == 1);
    CHECK(critical.needsRestoration());
    CHECK(critical.evaluateUrgency() == "CRITICAL");

    ConditionReport highByFlag("2026-01-01", "Inspector", 15, "Frame loose", true);
    CHECK(highByFlag.scoreOutOf10() == 10);
    CHECK(highByFlag.needsRestoration());
    CHECK(highByFlag.evaluateUrgency() == "HIGH");

    ConditionReport report("2026-01-01", "Alice", 8, "Clean", false);
    CHECK(report.inspectionDate() == "2026-01-01");
    CHECK(report.inspectorName() == "Alice");
    CHECK(report.notes() == "Clean");
    CHECK(report.evaluateUrgency() == "NORMAL");

    CHECK_THROWS_AS(report.degradeScore(-1, "invalid"), InvalidExhibitDataException);

    report.degradeScore(2, "");
    CHECK(report.scoreOutOf10() == 6);
    CHECK(report.notes() == "Clean");
    CHECK_FALSE(report.needsRestoration());

    report.degradeScore(2, "Humidity spike");
    CHECK(report.scoreOutOf10() == 4);
    CHECK(report.needsRestoration());
    CHECK(report.notes() == "Clean; Humidity spike");
    CHECK(report.evaluateUrgency() == "HIGH");

    report.degradeScore(10, "Dropped");
    CHECK(report.scoreOutOf10() == 1);
    CHECK(report.evaluateUrgency() == "CRITICAL");

    report.approveForDisplay(12, "Bob");
    CHECK(report.scoreOutOf10() == 10);
    CHECK(report.inspectorName() == "Bob");
    CHECK_FALSE(report.needsRestoration());

    report.approveForDisplay(5, "Bob");
    CHECK(report.scoreOutOf10() == 5);
    CHECK(report.needsRestoration());
}

TEST_CASE("ProvenanceRecord: chain verification, marking verified and summary", "[exhibits][ProvenanceRecord]") {
    ProvenanceRecord emptyProv;
    CHECK_FALSE(emptyProv.isVerified());
    CHECK_FALSE(emptyProv.verifyChain());

    ProvenanceRecord unverified("2021-03-01", "Estate", "Donation", false, "DOC-1");
    CHECK_FALSE(unverified.verifyChain());
    CHECK(unverified.summarizeOrigin() == "Donation from Estate on 2021-03-01 [unverified]");

    CHECK_THROWS_AS(unverified.markVerified(""), InvalidExhibitDataException);
    unverified.markVerified("DOC-99");
    CHECK(unverified.isVerified());
    CHECK(unverified.documentRef() == "DOC-99");
    CHECK(unverified.verifyChain());
    CHECK(unverified.summarizeOrigin() == "Donation from Estate on 2021-03-01 [verified]");

    ProvenanceRecord missingOwner("2021-03-01", "", "Gift", true, "DOC-2");
    CHECK_FALSE(missingOwner.verifyChain());
    CHECK(missingOwner.acquisitionDate() == "2021-03-01");
    CHECK(missingOwner.previousOwner().empty());
    CHECK(missingOwner.acquisitionMethod() == "Gift");
}

TEST_CASE("Exhibit: validation, status transitions, insurance and loan eligibility", "[exhibits][Exhibit]") {
    CHECK_THROWS_AS(makeSampleExhibit("", 9, true), InvalidExhibitDataException);
    CHECK_THROWS_AS(
        Exhibit("ID-1", "", 1900, Money(100.0), Dimensions(1, 1, 1, 1), Material(), HistoricalPeriod(), Author(),
                ProvenanceRecord(), ConditionReport()),
        InvalidExhibitDataException);

    Exhibit exhibit = makeSampleExhibit("EX-10", 9, true);
    CHECK(exhibit.inventoryId() == "EX-10");
    CHECK(exhibit.title() == "Starlight Study");
    CHECK(exhibit.creationYear() == 1890);
    CHECK(exhibit.estimatedValue().amount() == Catch::Approx(100000.0));
    CHECK(exhibit.dimensions().widthCm() == Catch::Approx(80.0));
    CHECK(exhibit.material().name() == "Oil on canvas");
    CHECK(exhibit.period().name() == "Modern Era");
    CHECK(exhibit.author().fullName() == "Ivan Petrov");
    CHECK(exhibit.provenance().documentRef() == "DOC-100");
    CHECK(exhibit.condition().scoreOutOf10() == 9);
    CHECK(exhibit.status() == ExhibitStatus::InStorage);

    CHECK(exhibit.calculateInsuranceValue().amount() == Catch::Approx(125000.0));
    CHECK(exhibit.isEligibleForLoan());

    exhibit.assignToDisplay();
    CHECK(exhibit.status() == ExhibitStatus::OnDisplay);
    CHECK(exhibit.isEligibleForLoan());

    // Updating condition to needing restoration pulls an OnDisplay exhibit back to InStorage.
    exhibit.updateCondition(ConditionReport("2026-02-01", "Tech", 4, "Needs varnish work", true));
    CHECK(exhibit.status() == ExhibitStatus::InStorage);
    CHECK_FALSE(exhibit.isEligibleForLoan());
    CHECK_THROWS_AS(exhibit.assignToDisplay(), ExhibitUnavailableException);

    exhibit.sendToRestoration();
    CHECK(exhibit.status() == ExhibitStatus::InRestoration);
    CHECK_FALSE(exhibit.isEligibleForLoan());
    CHECK_THROWS_AS(exhibit.markOnLoan(), ExhibitUnavailableException);

    exhibit.updateCondition(ConditionReport("2026-02-10", "Tech", 8, "Restored", false));
    exhibit.moveToStorage();
    CHECK(exhibit.status() == ExhibitStatus::InStorage);
    CHECK(exhibit.isEligibleForLoan());

    exhibit.markOnLoan();
    CHECK(exhibit.status() == ExhibitStatus::OnLoan);
    CHECK_FALSE(exhibit.isEligibleForLoan());
    CHECK_THROWS_AS(exhibit.assignToDisplay(), ExhibitUnavailableException);
    CHECK_THROWS_AS(exhibit.moveToStorage(), ExhibitUnavailableException);
    CHECK_THROWS_AS(exhibit.sendToRestoration(), ExhibitUnavailableException);

    Exhibit lowScore = makeSampleExhibit("EX-11", 6, true);
    CHECK_FALSE(lowScore.isEligibleForLoan());

    Exhibit unverified = makeSampleExhibit("EX-12", 9, false);
    CHECK_FALSE(unverified.isEligibleForLoan());
}

TEST_CASE("Painting, Sculpture and Artifact specialized behaviors", "[exhibits][subclasses]") {
    SECTION("Painting") {
        Painting watercolor(
            "P-1", "River Mist", 1905, Money(50000.0), Dimensions(50.0, 40.0, 4.0, 3.0),
            Material("Paper", 2, 20.0, 50.0), HistoricalPeriod("Modern", 1850, 1950, "Europe"),
            Author("Artist", 1870, 1940, "French", ""), ProvenanceRecord("2020", "Owner", "Gift", true, "D-1"),
            ConditionReport("2026", "Insp", 5, "Aged", false), "watercolor", "cotton", false);

        CHECK(watercolor.medium() == "watercolor");
        CHECK(watercolor.canvasType() == "cotton");
        CHECK_FALSE(watercolor.isFramed());
        CHECK(watercolor.assessVarnishState() == "Yellowed / requires cleaning");
        CHECK(watercolor.requiresUvFilter());

        watercolor.prepareFrameForTransit();
        CHECK(watercolor.isFramed());
        watercolor.prepareFrameForTransit();
        CHECK(watercolor.isFramed());

        Painting oil(
            "P-2", "Harbor", 1920, Money(70000.0), Dimensions(70.0, 50.0, 5.0, 6.0),
            Material("Linen", 2, 20.0, 50.0), HistoricalPeriod("Modern", 1850, 1950, "Europe"),
            Author("Artist", 1870, 1940, "French", ""), ProvenanceRecord("2020", "Owner", "Gift", true, "D-2"),
            ConditionReport("2026", "Insp", 9, "Fine", false), "oil", "linen", true);
        CHECK(oil.assessVarnishState() == "Stable protective varnish");
        CHECK_FALSE(oil.requiresUvFilter());

        Painting tempera(
            "P-3", "Icon", 1600, Money(90000.0), Dimensions(40.0, 50.0, 4.0, 4.0),
            Material("Wood", 2, 20.0, 50.0), HistoricalPeriod("Early Modern", 1500, 1700, "Eastern Europe"),
            Author("Unknown", 1550, 1620, "Unknown", ""), ProvenanceRecord("2020", "Owner", "Gift", true, "D-3"),
            ConditionReport("2026", "Insp", 8, "Stable", false), "tempera", "panel", true);
        CHECK(tempera.requiresUvFilter());
    }

    SECTION("Sculpture") {
        Sculpture small(
            "S-1", "Bust", 1850, Money(40000.0), Dimensions(40.0, 60.0, 40.0, 35.0),
            Material("Marble", 2, 20.0, 50.0), HistoricalPeriod("19th Century", 1800, 1900, "Italy"),
            Author("Sculptor", 1810, 1880, "Italian", ""), ProvenanceRecord("2021", "Villa", "Purchase", true, "D-4"),
            ConditionReport("2026", "Insp", 9, "Intact", false), true, false, "chisel");

        CHECK(small.pedestalRequired());
        CHECK_FALSE(small.isOutdoorCompatible());
        CHECK(small.carvingTechnique() == "chisel");
        CHECK(small.checkFloorLoad(35.0));
        CHECK_FALSE(small.checkFloorLoad(34.9));
        CHECK_FALSE(small.requiresAnchor());
        CHECK(small.planRigging() == "Standard two-person padded lift");

        Sculpture tall(
            "S-2", "Obelisk", 1800, Money(120000.0), Dimensions(60.0, 150.0, 60.0, 120.0),
            Material("Bronze", 1, 20.0, 50.0), HistoricalPeriod("19th Century", 1800, 1900, "France"),
            Author("Sculptor", 1770, 1830, "French", ""), ProvenanceRecord("2021", "Park", "Gift", true, "D-5"),
            ConditionReport("2026", "Insp", 9, "Intact", false), false, true, "casting");
        CHECK(tall.requiresAnchor());
        CHECK(tall.planRigging() == "Crane + reinforced anchor rigging");

        Sculpture heavy(
            "S-3", "Lion", 1820, Money(150000.0), Dimensions(100.0, 100.0, 100.0, 200.0),
            Material("Granite", 1, 20.0, 50.0), HistoricalPeriod("19th Century", 1800, 1900, "Egypt"),
            Author("Unknown", 1780, 1840, "Egyptian", ""), ProvenanceRecord("2021", "Estate", "Gift", true, "D-6"),
            ConditionReport("2026", "Insp", 9, "Intact", false), true, true, "carving");
        CHECK(heavy.requiresAnchor());
        CHECK(heavy.planRigging() == "Crane + reinforced anchor rigging");
    }

    SECTION("Artifact") {
        Artifact ancient(
            "A-1", "Amphora", -300, Money(80000.0), Dimensions(30.0, 45.0, 30.0, 5.0),
            Material("Terracotta", 4, 20.0, 40.0), HistoricalPeriod("Antiquity", -500, 300, "Greece"),
            Author("Unknown", -350, -290, "Greek", ""), ProvenanceRecord("2018", "Dig", "Excavation", true, "D-7"),
            ConditionReport("2026", "Insp", 8, "Complete", false), "Delphi", "Greek", false);

        CHECK(ancient.excavationSite() == "Delphi");
        CHECK(ancient.culture() == "Greek");
        CHECK_FALSE(ancient.authenticityCertified());
        CHECK(ancient.assessFragility() == 5);

        CHECK_THROWS_AS(ancient.certifyAuthenticity(""), InvalidExhibitDataException);
        ancient.certifyAuthenticity("CERT-01");
        CHECK(ancient.authenticityCertified());

        CHECK_THROWS_AS(ancient.linkToSite(""), InvalidExhibitDataException);
        ancient.linkToSite("Athens Agora");
        CHECK(ancient.excavationSite() == "Athens Agora");

        Artifact medieval(
            "A-2", "Coin", 1200, Money(5000.0), Dimensions(3.0, 3.0, 0.5, 0.05),
            Material("Silver", 2, 20.0, 50.0), HistoricalPeriod("Middle Ages", 600, 1400, "Europe"),
            Author("Mint", 1180, 1230, "European", ""), ProvenanceRecord("2019", "Hoard", "Find", true, "D-8"),
            ConditionReport("2026", "Insp", 9, "Clear", false), "Novgorod", "Medieval", true);
        CHECK(medieval.assessFragility() == 2);
    }
}
