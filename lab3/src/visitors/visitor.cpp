#include "visitors/visitor.hpp"

#include <algorithm>
#include <utility>

namespace museum {

Visitor::Visitor(std::string visitorId, std::string fullName, ContactInfo contact)
    : visitorId_(std::move(visitorId)), fullName_(std::move(fullName)), contact_(std::move(contact)) {}

void Visitor::linkMembership(const MembershipCard& card) {
    membership_ = card;
}

void Visitor::recordVisit(const Exhibition& exhibition) {
    if (!hasVisited(exhibition.exhibitionId())) {
        visitedExhibitionIds_.push_back(exhibition.exhibitionId());
    }
}

bool Visitor::hasVisited(const std::string& exhibitionId) const {
    return std::find(visitedExhibitionIds_.begin(), visitedExhibitionIds_.end(), exhibitionId) !=
           visitedExhibitionIds_.end();
}

double Visitor::getEligibleDiscount(int currentYear) const {
    if (membership_.isValidForYear(currentYear)) {
        return membership_.discountPercent();
    }
    return 0.0;
}

} // namespace museum
