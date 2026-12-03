#include "finance/ticket_office.hpp"
#include "exceptions/invalid_ticket_exception.hpp"

#include <utility>

namespace museum {

TicketOffice::TicketOffice(std::string officeId, Money baseTicketPrice)
    : officeId_(std::move(officeId)), baseTicketPrice_(std::move(baseTicketPrice)), totalRevenue_(0.0) {}

Ticket TicketOffice::issueTicket(const Visitor& visitor, const Exhibition& exhibition, const std::string& issueDate,
                                 int currentYear, const std::string& ticketType) {
    if (!exhibition.isActive()) {
        throw InvalidTicketException("Cannot sell ticket for inactive exhibition", exhibition.exhibitionId());
    }
    const std::string id = "TKT-" + std::to_string(soldTickets_.size() + 1);
    Ticket ticket(id, visitor.visitorId(), exhibition.exhibitionId(), baseTicketPrice_, issueDate, ticketType);
    ticket.applyMembershipDiscount(visitor, currentYear);
    totalRevenue_ = totalRevenue_.add(ticket.price());
    soldTickets_.push_back(ticket);
    return ticket;
}

void TicketOffice::validateTicket(const std::string& ticketId) {
    for (auto& ticket : soldTickets_) {
        if (ticket.ticketId() == ticketId) {
            ticket.validateEntry();
            return;
        }
    }
    throw InvalidTicketException("Ticket ID not found", ticketId);
}

Money TicketOffice::refundTicket(const std::string& ticketId) {
    for (auto& ticket : soldTickets_) {
        if (ticket.ticketId() == ticketId) {
            Money refunded = ticket.refundTicket();
            totalRevenue_ = totalRevenue_.subtract(refunded);
            return refunded;
        }
    }
    throw InvalidTicketException("Ticket ID not found for refund", ticketId);
}

Money TicketOffice::calculateDailySales(const std::string& date) const {
    Money dailyTotal(0.0, baseTicketPrice_.currency(), baseTicketPrice_.exchangeRateToRub());
    for (const auto& ticket : soldTickets_) {
        if (ticket.issueDate() == date) {
            dailyTotal = dailyTotal.add(ticket.price());
        }
    }
    return dailyTotal;
}

} // namespace museum
