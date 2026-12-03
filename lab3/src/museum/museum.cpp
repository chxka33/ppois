#include "museum/museum.hpp"
#include "exceptions/exhibit_not_found_exception.hpp"
#include "exceptions/hall_capacity_exceeded_exception.hpp"
#include "exceptions/invalid_exhibit_data_exception.hpp"
#include "exceptions/invalid_ticket_exception.hpp"

#include <utility>

namespace museum {

Museum::Museum(std::string name, Address address, StorageVault vault, SecuritySystem security,
               RestorationLab restorationLab, TicketOffice ticketOffice, TourSchedule tourSchedule,
               StaffDirectory staff, BudgetAccount budget, MuseumShop shop)
    : name_(std::move(name)),
      address_(std::move(address)),
      vault_(std::move(vault)),
      security_(std::move(security)),
      restorationLab_(std::move(restorationLab)),
      ticketOffice_(std::move(ticketOffice)),
      tourSchedule_(std::move(tourSchedule)),
      staff_(std::move(staff)),
      budget_(std::move(budget)),
      shop_(std::move(shop)) {}

void Museum::addHall(const ExhibitionHall& hall) {
    halls_.push_back(hall);
}

void Museum::registerExhibit(const std::shared_ptr<Exhibit>& exhibit) {
    if (!exhibit) {
        throw InvalidExhibitDataException("Cannot register null exhibit");
    }
    exhibits_.push_back(exhibit);
}

std::shared_ptr<Exhibit> Museum::findExhibit(const std::string& exhibitId) const {
    for (const auto& exhibit : exhibits_) {
        if (exhibit->inventoryId() == exhibitId) {
            return exhibit;
        }
    }
    throw ExhibitNotFoundException("Exhibit not found in museum registry", exhibitId);
}

void Museum::placeExhibitInHall(const std::string& exhibitId, const std::string& hallId) {
    auto exhibit = findExhibit(exhibitId);
    for (auto& hall : halls_) {
        if (hall.hallId() == hallId) {
            hall.addExhibit(*exhibit);
            return;
        }
    }
    throw HallCapacityExceededException("Target exhibition hall not found", hallId);
}

void Museum::openNewExhibition(Exhibition exhibition) {
    exhibition.openExhibition();
    exhibitions_.push_back(std::move(exhibition));
}

Ticket Museum::sellVisitorTicket(Visitor& visitor, const std::string& exhibitionId,
                                 const std::string& date, int currentYear) {
    for (const auto& exhibition : exhibitions_) {
        if (exhibition.exhibitionId() == exhibitionId) {
            Ticket ticket = ticketOffice_.issueTicket(visitor, exhibition, date, currentYear, "Standard");
            visitor.recordVisit(exhibition);
            budget_.deposit(ticket.price());
            return ticket;
        }
    }
    throw InvalidTicketException("Exhibition not found for ticket sale", exhibitionId);
}

void Museum::scheduleVisitorTour(const GuidedTour& tour, const Visitor& visitor) {
    GuidedTour updatedTour = tour;
    updatedTour.registerVisitor(visitor);
    tourSchedule_.addTour(updatedTour);
}

void Museum::requestRestoration(const std::string& taskId, const std::string& exhibitId,
                                const std::string& restorerName, const std::string& description,
                                int targetScore, const Money& cost) {
    auto exhibit = findExhibit(exhibitId);
    budget_.withdraw(cost);
    RestorationTask task(taskId, exhibitId, restorerName, description, targetScore, cost);
    restorationLab_.submitTask(std::move(task), *exhibit);
}

void Museum::processLoan(LoanAgreement agreement) {
    auto exhibit = findExhibit(agreement.exhibitId());
    agreement.approveAgreement(*exhibit);
    loans_.push_back(std::move(agreement));
}

void Museum::addDonation(const Donation& donation) {
    budget_.acceptDonation(donation);
    donations_.push_back(donation);
}

void Museum::addFeedback(const VisitorFeedback& feedback) {
    feedbacks_.push_back(feedback);
}

AnalyticsReport Museum::generateAnalyticsReport(const std::string& reportId) const {
    Money donationsTotal(0.0);
    for (const auto& donation : donations_) {
        donationsTotal = donationsTotal.add(donation.amount());
    }
    const int visitors = static_cast<int>(ticketOffice_.soldTickets().size());
    AnalyticsReport report(reportId, visitors, ticketOffice_.totalRevenue(),
                           shop_.shopRevenue(), donationsTotal);
    report.updateAverageRating(feedbacks_);
    return report;
}

} // namespace museum
