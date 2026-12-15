#include "finance/ticket.hpp"
#include "exceptions/invalid_ticket_exception.hpp"

#include <utility>

namespace museum {

Ticket::Ticket(std::string ticketId, std::string visitorId, std::string exhibitionId, Money price,
               std::string issueDate, std::string ticketType)
    : ticketId_(std::move(ticketId)),
      visitorId_(std::move(visitorId)),
      exhibitionId_(std::move(exhibitionId)),
      price_(std::move(price)),
      issueDate_(std::move(issueDate)),
      ticketType_(std::move(ticketType)) {}

void Ticket::validateEntry() {
    if (validated_) {
        throw InvalidTicketException("Ticket has already been used", ticketId_);
    }
    validated_ = true;
}

void Ticket::applyMembershipDiscount(const Visitor& visitor, int currentYear) {
    const double discount = visitor.getEligibleDiscount(currentYear);
    if (discount > 0.0) {
        price_ = price_.applyDiscount(discount);
    }
}

Money Ticket::refundTicket() {
    if (validated_) {
        throw InvalidTicketException("Cannot refund an already validated ticket", ticketId_);
    }
    Money refunded = price_;
    price_ = Money(0.0, price_.currency(), price_.exchangeRateToRub());
    return refunded;
}

} // namespace museum
