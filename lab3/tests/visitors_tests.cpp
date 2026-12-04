#include <catch2/catch_approx.hpp>
#include <catch2/catch_test_macros.hpp>

#include "exceptions/visitor_not_found_exception.hpp"
#include "exhibitions/exhibition.hpp"
#include "visitors/audio_guide.hpp"
#include "visitors/membership_card.hpp"
#include "visitors/visitor.hpp"
#include "visitors/visitor_feedback.hpp"

using namespace museum;

TEST_CASE("MembershipCard: validity, discount clamping, calculation and upgrades", "[visitors][MembershipCard]") {
    MembershipCard defCard;
    CHECK(defCard.cardNumber().empty());
    CHECK_FALSE(defCard.isActive());
    CHECK_FALSE(defCard.isValidForYear(2026));

    MembershipCard clamped("CARD-0", "Silver", 150.0, 2027, true);
    CHECK(clamped.discountPercent() == Catch::Approx(100.0));

    MembershipCard inactive("CARD-1", "Bronze", 20.0, 2027, false);
    CHECK(inactive.cardNumber() == "CARD-1");
    CHECK(inactive.tierName() == "Bronze");
    CHECK(inactive.expiryYear() == 2027);
    CHECK_FALSE(inactive.isActive());
    CHECK_FALSE(inactive.isValidForYear(2026));
    CHECK(inactive.calculateDiscountedPrice(Money(500.0)).amount() == Catch::Approx(500.0));

    inactive.upgradeTier("Gold", 25.0);
    CHECK(inactive.isActive());
    CHECK(inactive.tierName() == "Gold");
    CHECK(inactive.discountPercent() == Catch::Approx(25.0));
    CHECK(inactive.isValidForYear(2026));
    CHECK(inactive.isValidForYear(2027));
    CHECK_FALSE(inactive.isValidForYear(2028));
    CHECK(inactive.calculateDiscountedPrice(Money(500.0)).amount() == Catch::Approx(375.0));
}

TEST_CASE("VisitorFeedback: rating clamping, sentiment flags and summary", "[visitors][VisitorFeedback]") {
    VisitorFeedback defFb;
    CHECK(defFb.rating() == 5);
    CHECK(defFb.isPositive());
    CHECK_FALSE(defFb.isNegative());

    VisitorFeedback low("FB-1", "V-1", "EXH-1", 0, "Too crowded");
    CHECK(low.feedbackId() == "FB-1");
    CHECK(low.visitorId() == "V-1");
    CHECK(low.exhibitionId() == "EXH-1");
    CHECK(low.rating() == 1);
    CHECK(low.comment() == "Too crowded");
    CHECK(low.isNegative());
    CHECK_FALSE(low.isPositive());
    CHECK(low.formatSummary() == "[1/5] Visitor V-1: Too crowded");

    VisitorFeedback neutral("FB-2", "V-2", "EXH-1", 3, "Okay");
    CHECK_FALSE(neutral.isPositive());
    CHECK_FALSE(neutral.isNegative());

    VisitorFeedback high("FB-3", "V-3", "EXH-1", 10, "Wonderful");
    CHECK(high.rating() == 5);
    CHECK(high.isPositive());
    CHECK_FALSE(high.isNegative());
}

TEST_CASE("Visitor: visits tracking, membership linking and discount eligibility", "[visitors][Visitor]") {
    ContactInfo contact("elena@mail.by", "+375291234567");
    Visitor visitor("V-10", "Elena Smirnova", contact);

    CHECK(visitor.visitorId() == "V-10");
    CHECK(visitor.fullName() == "Elena Smirnova");
    CHECK(visitor.contact().email() == "elena@mail.by");
    CHECK(visitor.getEligibleDiscount(2026) == Catch::Approx(0.0));

    MembershipCard card("M-10", "Gold", 30.0, 2027, true);
    visitor.linkMembership(card);
    CHECK(visitor.membership().cardNumber() == "M-10");
    CHECK(visitor.getEligibleDiscount(2026) == Catch::Approx(30.0));
    CHECK(visitor.getEligibleDiscount(2028) == Catch::Approx(0.0));

    Exhibition exh1("EXH-1", "Baroque", "Art", "2026-01-01", "2026-12-31");
    Exhibition exh2("EXH-2", "Sculpture", "3D", "2026-01-01", "2026-12-31");

    visitor.recordVisit(exh1);
    visitor.recordVisit(exh1);
    visitor.recordVisit(exh2);

    CHECK(visitor.visitedExhibitionIds().size() == 2);
    CHECK(visitor.hasVisited("EXH-1"));
    CHECK(visitor.hasVisited("EXH-2"));
    CHECK_FALSE(visitor.hasVisited("EXH-3"));
}

TEST_CASE("AudioGuide: assignment, battery drain, low-battery rejection and recharge", "[visitors][AudioGuide]") {
    AudioGuide defGuide;
    CHECK(defGuide.batteryPercent() == 100);
    CHECK(defGuide.isAvailable());
    CHECK_FALSE(defGuide.needsCharging());

    AudioGuide guide("AG-1", "RU", 150);
    CHECK(guide.deviceId() == "AG-1");
    CHECK(guide.language() == "RU");
    CHECK(guide.batteryPercent() == 100);

    Visitor v1("V-1", "Ivan", ContactInfo("i@m.by", "1234567"));
    Visitor v2("V-2", "Anna", ContactInfo("a@m.by", "7654321"));

    guide.assignToVisitor(v1);
    CHECK_FALSE(guide.isAvailable());
    CHECK(guide.assignedVisitorId() == "V-1");
    CHECK_THROWS_AS(guide.assignToVisitor(v2), VisitorNotFoundException);

    guide.returnDevice(-10);
    CHECK(guide.batteryPercent() == 100);
    CHECK(guide.isAvailable());
    CHECK(guide.assignedVisitorId().empty());

    guide.assignToVisitor(v1);
    guide.returnDevice(85);
    CHECK(guide.batteryPercent() == 15);
    CHECK(guide.needsCharging());
    CHECK_THROWS_AS(guide.assignToVisitor(v2), VisitorNotFoundException);

    guide.recharge();
    CHECK(guide.batteryPercent() == 100);
    CHECK_FALSE(guide.needsCharging());

    guide.assignToVisitor(v2);
    guide.returnDevice(200);
    CHECK(guide.batteryPercent() == 0);
}
