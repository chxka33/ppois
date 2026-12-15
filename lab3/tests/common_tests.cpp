#include <catch2/catch_approx.hpp>
#include <catch2/catch_test_macros.hpp>

#include "common/address.hpp"
#include "common/contact_info.hpp"
#include "common/dimensions.hpp"
#include "common/money.hpp"
#include "common/time_slot.hpp"
#include "exceptions/insufficient_funds_exception.hpp"
#include "exceptions/tour_schedule_conflict_exception.hpp"

using namespace museum;

TEST_CASE("Address: construction, formatting, city comparison and postal validation", "[common][Address]") {
    Address defaultAddr;
    CHECK(defaultAddr.country().empty());
    CHECK(defaultAddr.city().empty());
    CHECK(defaultAddr.street().empty());
    CHECK(defaultAddr.building().empty());
    CHECK(defaultAddr.postalCode().empty());
    CHECK_FALSE(defaultAddr.validatePostalCode());

    Address minsk("Belarus", "Minsk", "Independence Ave", "10", "220030");
    Address minskOther("Belarus", "Minsk", "Lenina", "5", "220004");
    Address brest("Belarus", "Brest", "Sovetskaya", "1", "224000");
    Address foreignMinsk("Poland", "Minsk", "Main", "2", "05-300");

    CHECK(minsk.country() == "Belarus");
    CHECK(minsk.city() == "Minsk");
    CHECK(minsk.street() == "Independence Ave");
    CHECK(minsk.building() == "10");
    CHECK(minsk.postalCode() == "220030");
    CHECK(minsk.formatFullAddress() == "220030, Belarus, Minsk, Independence Ave, 10");

    CHECK(minsk.isSameCity(minskOther));
    CHECK_FALSE(minsk.isSameCity(brest));
    CHECK_FALSE(minsk.isSameCity(foreignMinsk));

    CHECK(minsk.validatePostalCode());
    CHECK(Address("UK", "London", "Museum St", "1", "SW1A-1AA").validatePostalCode());
    CHECK(Address("A", "B", "C", "1", "12345").validatePostalCode());
    CHECK(Address("A", "B", "C", "1", "1234567890").validatePostalCode());

    CHECK_FALSE(Address("A", "B", "C", "1", "1234").validatePostalCode());
    CHECK_FALSE(Address("A", "B", "C", "1", "12345678901").validatePostalCode());
    CHECK_FALSE(Address("A", "B", "C", "1", "220 30").validatePostalCode());
    CHECK_FALSE(Address("A", "B", "C", "1", "220@30").validatePostalCode());
}

TEST_CASE("ContactInfo: validation and contact card formatting", "[common][ContactInfo]") {
    ContactInfo defaultContact;
    CHECK(defaultContact.email().empty());
    CHECK(defaultContact.phone().empty());
    CHECK(defaultContact.preferredChannel() == "email");
    CHECK_FALSE(defaultContact.validateEmail());
    CHECK_FALSE(defaultContact.validatePhone());

    ContactInfo contact("curator@museum.by", "+375 (29) 123-45-67", "phone");
    CHECK(contact.email() == "curator@museum.by");
    CHECK(contact.phone() == "+375 (29) 123-45-67");
    CHECK(contact.preferredChannel() == "phone");
    CHECK(contact.validateEmail());
    CHECK(contact.validatePhone());
    CHECK(contact.formatContactCard() == "Email: curator@museum.by | Phone: +375 (29) 123-45-67 (preferred: phone)");

    CHECK_FALSE(ContactInfo("plainaddress", "1234567").validateEmail());
    CHECK_FALSE(ContactInfo("@museum.by", "1234567").validateEmail());
    CHECK_FALSE(ContactInfo("user@museum", "1234567").validateEmail());
    CHECK_FALSE(ContactInfo("a.b@museum", "1234567").validateEmail());
    CHECK_FALSE(ContactInfo("user@museum.", "1234567").validateEmail());

    CHECK_FALSE(ContactInfo("a@b.c", "123456").validatePhone());
    CHECK(ContactInfo("a@b.c", "123-4567").validatePhone());
}

TEST_CASE("Dimensions: volume, box fitting and oversize thresholds", "[common][Dimensions]") {
    Dimensions emptyDim;
    CHECK(emptyDim.widthCm() == Catch::Approx(0.0));
    CHECK(emptyDim.heightCm() == Catch::Approx(0.0));
    CHECK(emptyDim.depthCm() == Catch::Approx(0.0));
    CHECK(emptyDim.weightKg() == Catch::Approx(0.0));
    CHECK(emptyDim.calculateVolumeM3() == Catch::Approx(0.0));
    CHECK_FALSE(emptyDim.isOversized());

    Dimensions paintingDim(100.0, 200.0, 50.0, 25.0);
    CHECK(paintingDim.widthCm() == Catch::Approx(100.0));
    CHECK(paintingDim.heightCm() == Catch::Approx(200.0));
    CHECK(paintingDim.depthCm() == Catch::Approx(50.0));
    CHECK(paintingDim.weightKg() == Catch::Approx(25.0));
    CHECK(paintingDim.calculateVolumeM3() == Catch::Approx(1.0));

    CHECK(paintingDim.fitsInBox(Dimensions(100.0, 200.0, 50.0, 25.0)));
    CHECK(paintingDim.fitsInBox(Dimensions(120.0, 220.0, 60.0, 30.0)));
    CHECK_FALSE(paintingDim.fitsInBox(Dimensions(99.0, 220.0, 60.0, 30.0)));
    CHECK_FALSE(paintingDim.fitsInBox(Dimensions(120.0, 199.0, 60.0, 30.0)));
    CHECK_FALSE(paintingDim.fitsInBox(Dimensions(120.0, 220.0, 49.0, 30.0)));
    CHECK_FALSE(paintingDim.fitsInBox(Dimensions(120.0, 220.0, 60.0, 24.0)));

    CHECK_FALSE(Dimensions(250.0, 250.0, 250.0, 500.0).isOversized());
    CHECK(Dimensions(250.1, 100.0, 100.0, 10.0).isOversized());
    CHECK(Dimensions(100.0, 250.1, 100.0, 10.0).isOversized());
    CHECK(Dimensions(100.0, 100.0, 250.1, 10.0).isOversized());
    CHECK(Dimensions(100.0, 100.0, 100.0, 500.1).isOversized());
}

TEST_CASE("Money: currency conversion, arithmetic, discounts and errors", "[common][Money]") {
    Money defaultMoney;
    CHECK(defaultMoney.amount() == Catch::Approx(0.0));
    CHECK(defaultMoney.currency() == "RUB");
    CHECK(defaultMoney.exchangeRateToRub() == Catch::Approx(1.0));

    CHECK_THROWS_AS(Money(100.0, "USD", 0.0), InsufficientFundsException);
    CHECK_THROWS_AS(Money(100.0, "USD", -5.0), InsufficientFundsException);

    Money rub(1000.0);
    Money usd(10.0, "USD", 90.0);
    CHECK(usd.convertToRub() == Catch::Approx(900.0));

    Money sumRub = rub.add(usd);
    CHECK(sumRub.currency() == "RUB");
    CHECK(sumRub.amount() == Catch::Approx(1900.0));

    Money sumUsd = usd.add(Money(90.0, "RUB", 1.0));
    CHECK(sumUsd.currency() == "USD");
    CHECK(sumUsd.amount() == Catch::Approx(11.0));

    Money diff = rub.subtract(usd);
    CHECK(diff.amount() == Catch::Approx(100.0));
    Money zeroDiff = rub.subtract(Money(1000.0));
    CHECK(zeroDiff.amount() == Catch::Approx(0.0));

    CHECK_THROWS_AS(usd.subtract(rub), InsufficientFundsException);

    Money discounted = rub.applyDiscount(25.0);
    CHECK(discounted.amount() == Catch::Approx(750.0));
    CHECK(rub.applyDiscount(0.0).amount() == Catch::Approx(1000.0));
    CHECK(rub.applyDiscount(100.0).amount() == Catch::Approx(0.0));
    CHECK_THROWS_AS(rub.applyDiscount(-0.1), InsufficientFundsException);
    CHECK_THROWS_AS(rub.applyDiscount(100.1), InsufficientFundsException);
}

TEST_CASE("TimeSlot: validation, duration, overlaps and hour containment", "[common][TimeSlot]") {
    TimeSlot emptySlot;
    CHECK(emptySlot.date().empty());
    CHECK(emptySlot.startHour() == 0);
    CHECK(emptySlot.endHour() == 0);
    CHECK(emptySlot.durationHours() == 0);

    CHECK_THROWS_AS(TimeSlot("2026-12-03", -1, 12), TourScheduleConflictException);
    CHECK_THROWS_AS(TimeSlot("2026-12-03", 10, 25), TourScheduleConflictException);
    CHECK_THROWS_AS(TimeSlot("2026-12-03", 12, 12), TourScheduleConflictException);
    CHECK_THROWS_AS(TimeSlot("2026-12-03", 14, 12), TourScheduleConflictException);

    TimeSlot morning("2026-12-03", 10, 12);
    TimeSlot overlapping("2026-12-03", 11, 14);
    TimeSlot adjacent("2026-12-03", 12, 14);
    TimeSlot earlier("2026-12-03", 8, 10);
    TimeSlot otherDay("2026-12-04", 10, 12);

    CHECK(morning.date() == "2026-12-03");
    CHECK(morning.startHour() == 10);
    CHECK(morning.endHour() == 12);
    CHECK(morning.durationHours() == 2);

    CHECK(morning.overlapsWith(overlapping));
    CHECK(overlapping.overlapsWith(morning));
    CHECK_FALSE(morning.overlapsWith(adjacent));
    CHECK_FALSE(morning.overlapsWith(earlier));
    CHECK_FALSE(morning.overlapsWith(otherDay));

    CHECK_FALSE(morning.containsHour(9));
    CHECK(morning.containsHour(10));
    CHECK(morning.containsHour(11));
    CHECK_FALSE(morning.containsHour(12));
}
