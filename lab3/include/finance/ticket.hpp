#pragma once

#include "common/money.hpp"
#include "visitors/visitor.hpp"

#include <string>

namespace museum {

class Ticket {
public:
    Ticket() = default;
    Ticket(std::string ticketId, std::string visitorId, std::string exhibitionId, Money price,
           std::string issueDate, std::string ticketType);

    const std::string& ticketId() const noexcept { return ticketId_; }
    const std::string& visitorId() const noexcept { return visitorId_; }
    const std::string& exhibitionId() const noexcept { return exhibitionId_; }
    const Money& price() const noexcept { return price_; }
    const std::string& issueDate() const noexcept { return issueDate_; }
    bool isValidated() const noexcept { return validated_; }
    const std::string& ticketType() const noexcept { return ticketType_; }

    void validateEntry();
    void applyMembershipDiscount(const Visitor& visitor, int currentYear);
    Money refundTicket();

private:
    std::string ticketId_;
    std::string visitorId_;
    std::string exhibitionId_;
    Money price_;
    std::string issueDate_;
    bool validated_ = false;
    std::string ticketType_ = "Standard";
};

} // namespace museum
