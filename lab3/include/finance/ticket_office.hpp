#pragma once

#include "exhibitions/exhibition.hpp"
#include "common/money.hpp"
#include "finance/ticket.hpp"
#include "visitors/visitor.hpp"

#include <string>
#include <vector>

namespace museum {

class TicketOffice {
public:
    TicketOffice() = default;
    TicketOffice(std::string officeId, Money baseTicketPrice);

    const std::string& officeId() const noexcept { return officeId_; }
    const Money& baseTicketPrice() const noexcept { return baseTicketPrice_; }
    const std::vector<Ticket>& soldTickets() const noexcept { return soldTickets_; }
    const Money& totalRevenue() const noexcept { return totalRevenue_; }

    Ticket issueTicket(const Visitor& visitor, const Exhibition& exhibition, const std::string& issueDate,
                       int currentYear, const std::string& ticketType);
    void validateTicket(const std::string& ticketId);
    Money refundTicket(const std::string& ticketId);
    Money calculateDailySales(const std::string& date) const;

private:
    std::string officeId_;
    Money baseTicketPrice_;
    std::vector<Ticket> soldTickets_;
    Money totalRevenue_;
};

} // namespace museum
