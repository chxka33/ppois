#include <catch2/catch_approx.hpp>
#include <catch2/catch_test_macros.hpp>

#include "exceptions/exhibit_not_found_exception.hpp"
#include "exceptions/insufficient_funds_exception.hpp"
#include "exceptions/invalid_ticket_exception.hpp"
#include "exhibitions/exhibition.hpp"
#include "finance/budget_account.hpp"
#include "finance/donation.hpp"
#include "finance/museum_shop.hpp"
#include "finance/souvenir_item.hpp"
#include "finance/ticket.hpp"
#include "finance/ticket_office.hpp"

using namespace museum;

TEST_CASE("Donation and BudgetAccount: restrictions, deposits, withdrawals and remaining ratio",
          "[finance][BudgetAccount]") {
    Donation general("DON-1", "Patron A", Money(5000.0), "General", "2026-01-10");
    Donation emptyPurpose("DON-2", "Patron B", Money(2000.0), "", "2026-01-11");
    Donation restricted("DON-3", "Foundation", Money(1000.0, "USD", 90.0), "Restoration", "2026-01-12");

    CHECK(general.donationId() == "DON-1");
    CHECK(general.donorName() == "Patron A");
    CHECK(general.purpose() == "General");
    CHECK(general.date() == "2026-01-10");
    CHECK_FALSE(general.isRestricted());
    CHECK_FALSE(emptyPurpose.isRestricted());
    CHECK(restricted.isRestricted());
    CHECK(general.formatReceipt().find("Receipt DON-1: Patron A donated") != std::string::npos);

    BudgetAccount emptyAccount("ACC-0", "Empty", Money(0.0));
    CHECK(emptyAccount.calculateRemainingRatio() == Catch::Approx(0.0));

    BudgetAccount account("ACC-1", "Exhibitions", Money(100000.0));
    CHECK(account.accountId() == "ACC-1");
    CHECK(account.departmentName() == "Exhibitions");
    CHECK(account.balance().amount() == Catch::Approx(100000.0));
    CHECK(account.spentAmount().amount() == Catch::Approx(0.0));
    CHECK(account.calculateRemainingRatio() == Catch::Approx(1.0));

    account.acceptDonation(restricted);
    CHECK(account.balance().amount() == Catch::Approx(190000.0));

    account.withdraw(Money(95000.0));
    CHECK(account.balance().amount() == Catch::Approx(95000.0));
    CHECK(account.spentAmount().amount() == Catch::Approx(95000.0));
    CHECK(account.calculateRemainingRatio() == Catch::Approx(0.5));

    CHECK_FALSE(account.hasSufficientFunds(Money(96000.0)));
    CHECK_THROWS_AS(account.withdraw(Money(96000.0)), InsufficientFundsException);
}

TEST_CASE("SouvenirItem and MuseumShop: stock management, sales and valuation", "[finance][MuseumShop]") {
    SouvenirItem clamped("SKU-0", "Pin", Money(100.0), -5);
    CHECK(clamped.stockQuantity() == 0);
    CHECK_FALSE(clamped.isInStock(1));
    CHECK_FALSE(clamped.isInStock(0));
    CHECK_THROWS_AS(clamped.sellUnits(1), InsufficientFundsException);

    clamped.restock(0);
    CHECK(clamped.stockQuantity() == 0);
    clamped.restock(3);
    CHECK(clamped.stockQuantity() == 3);

    SouvenirItem album("SKU-1", "Art Album", Money(1200.0), 10);
    CHECK(album.sku() == "SKU-1");
    CHECK(album.name() == "Art Album");
    CHECK(album.price().amount() == Catch::Approx(1200.0));

    MuseumShop shop("SHOP-1");
    CHECK(shop.shopId() == "SHOP-1");
    shop.addProduct(album);
    shop.addProduct(clamped);
    CHECK(shop.inventory().size() == 2);
    CHECK(shop.calculateInventoryValue().amount() == Catch::Approx(12300.0));
    CHECK(shop.getLowStockCount(5) == 1);

    Money sale = shop.purchaseItem("SKU-1", 6);
    CHECK(sale.amount() == Catch::Approx(7200.0));
    CHECK(shop.shopRevenue().amount() == Catch::Approx(7200.0));
    CHECK(shop.getLowStockCount(5) == 2);
    CHECK(shop.calculateInventoryValue().amount() == Catch::Approx(5100.0));

    CHECK_THROWS_AS(shop.purchaseItem("UNKNOWN", 1), ExhibitNotFoundException);
    CHECK_THROWS_AS(shop.purchaseItem("SKU-1", 10), InsufficientFundsException);
}

TEST_CASE("Ticket and TicketOffice: issuance, discounts, validation, refunds and daily sales",
          "[finance][TicketOffice]") {
    Visitor goldVisitor("V-1", "Olga", ContactInfo("o@m.by", "1234567"));
    goldVisitor.linkMembership(MembershipCard("MC-1", "Gold", 25.0, 2027, true));

    Visitor regularVisitor("V-2", "Ivan", ContactInfo("i@m.by", "7654321"));

    Exhibition inactiveExh("EXH-OFF", "Upcoming", "Art", "2026-01-01", "2026-12-31");
    Exhibition activeExh("EXH-ON", "Masterpieces", "Art", "2026-01-01", "2026-12-31");
    activeExh.assignHall(ExhibitionHall("H-1", "Hall 1", 1, 10, ClimateSensor("S-1", "Hall 1", 18, 22, 45, 55)));
    activeExh.openExhibition();

    TicketOffice office("OFF-1", Money(500.0));
    CHECK(office.officeId() == "OFF-1");
    CHECK(office.baseTicketPrice().amount() == Catch::Approx(500.0));

    CHECK_THROWS_AS(office.issueTicket(regularVisitor, inactiveExh, "2026-12-03", 2026, "Standard"),
                    InvalidTicketException);

    Ticket t1 = office.issueTicket(goldVisitor, activeExh, "2026-12-03", 2026, "VIP");
    CHECK(t1.ticketId() == "TKT-1");
    CHECK(t1.visitorId() == "V-1");
    CHECK(t1.exhibitionId() == "EXH-ON");
    CHECK(t1.issueDate() == "2026-12-03");
    CHECK(t1.ticketType() == "VIP");
    CHECK(t1.price().amount() == Catch::Approx(375.0));
    CHECK_FALSE(t1.isValidated());

    Ticket t2 = office.issueTicket(regularVisitor, activeExh, "2026-12-04", 2026, "Standard");
    CHECK(t2.price().amount() == Catch::Approx(500.0));
    CHECK(office.soldTickets().size() == 2);
    CHECK(office.totalRevenue().amount() == Catch::Approx(875.0));
    CHECK(office.calculateDailySales("2026-12-03").amount() == Catch::Approx(375.0));
    CHECK(office.calculateDailySales("2026-12-04").amount() == Catch::Approx(500.0));

    office.validateTicket("TKT-1");
    CHECK(office.soldTickets()[0].isValidated());
    CHECK_THROWS_AS(office.validateTicket("TKT-1"), InvalidTicketException);
    CHECK_THROWS_AS(office.validateTicket("NO-SUCH"), InvalidTicketException);
    CHECK_THROWS_AS(office.refundTicket("TKT-1"), InvalidTicketException);
    CHECK_THROWS_AS(office.refundTicket("NO-SUCH"), InvalidTicketException);

    Money refunded = office.refundTicket("TKT-2");
    CHECK(refunded.amount() == Catch::Approx(500.0));
    CHECK(office.totalRevenue().amount() == Catch::Approx(375.0));
}
