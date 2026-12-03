#pragma once

#include "common/contact_info.hpp"
#include "exhibitions/exhibition.hpp"
#include "visitors/membership_card.hpp"

#include <string>
#include <vector>

namespace museum {

class Visitor {
public:
    Visitor() = default;
    Visitor(std::string visitorId, std::string fullName, ContactInfo contact);

    const std::string& visitorId() const noexcept { return visitorId_; }
    const std::string& fullName() const noexcept { return fullName_; }
    const ContactInfo& contact() const noexcept { return contact_; }
    const MembershipCard& membership() const noexcept { return membership_; }
    const std::vector<std::string>& visitedExhibitionIds() const noexcept { return visitedExhibitionIds_; }

    void linkMembership(const MembershipCard& card);
    void recordVisit(const Exhibition& exhibition);
    bool hasVisited(const std::string& exhibitionId) const;
    double getEligibleDiscount(int currentYear) const;

private:
    std::string visitorId_;
    std::string fullName_;
    ContactInfo contact_;
    MembershipCard membership_;
    std::vector<std::string> visitedExhibitionIds_;
};

} // namespace museum
