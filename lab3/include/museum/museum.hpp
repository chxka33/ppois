#pragma once

#include "common/address.hpp"
#include "museum/analytics_report.hpp"
#include "finance/budget_account.hpp"
#include "finance/donation.hpp"
#include "exhibits/exhibit.hpp"
#include "exhibitions/exhibition.hpp"
#include "facilities/exhibition_hall.hpp"
#include "exhibitions/guided_tour.hpp"
#include "exhibitions/loan_agreement.hpp"
#include "finance/museum_shop.hpp"
#include "facilities/restoration_lab.hpp"
#include "museum/security_system.hpp"
#include "staff/staff_directory.hpp"
#include "facilities/storage_vault.hpp"
#include "finance/ticket.hpp"
#include "finance/ticket_office.hpp"
#include "exhibitions/tour_schedule.hpp"
#include "visitors/visitor.hpp"
#include "visitors/visitor_feedback.hpp"

#include <memory>
#include <string>
#include <vector>

namespace museum {

class Museum {
public:
    Museum(std::string name, Address address, StorageVault vault, SecuritySystem security,
           RestorationLab restorationLab, TicketOffice ticketOffice, TourSchedule tourSchedule,
           StaffDirectory staff, BudgetAccount budget, MuseumShop shop);

    const std::string& name() const noexcept { return name_; }
    const Address& address() const noexcept { return address_; }
    const std::vector<std::shared_ptr<Exhibit>>& exhibits() const noexcept { return exhibits_; }
    const std::vector<ExhibitionHall>& halls() const noexcept { return halls_; }
    const StorageVault& vault() const noexcept { return vault_; }
    SecuritySystem& security() noexcept { return security_; }
    const std::vector<Exhibition>& exhibitions() const noexcept { return exhibitions_; }
    const RestorationLab& restorationLab() const noexcept { return restorationLab_; }
    const TicketOffice& ticketOffice() const noexcept { return ticketOffice_; }
    const TourSchedule& tourSchedule() const noexcept { return tourSchedule_; }
    StaffDirectory& staff() noexcept { return staff_; }
    BudgetAccount& budget() noexcept { return budget_; }
    MuseumShop& shop() noexcept { return shop_; }
    const std::vector<LoanAgreement>& loans() const noexcept { return loans_; }
    const std::vector<VisitorFeedback>& feedbacks() const noexcept { return feedbacks_; }

    void addHall(const ExhibitionHall& hall);
    void registerExhibit(const std::shared_ptr<Exhibit>& exhibit);
    std::shared_ptr<Exhibit> findExhibit(const std::string& exhibitId) const;
    void placeExhibitInHall(const std::string& exhibitId, const std::string& hallId);
    void openNewExhibition(Exhibition exhibition);
    Ticket sellVisitorTicket(Visitor& visitor, const std::string& exhibitionId,
                             const std::string& date, int currentYear);
    void scheduleVisitorTour(const GuidedTour& tour, const Visitor& visitor);
    void requestRestoration(const std::string& taskId, const std::string& exhibitId,
                            const std::string& restorerName, const std::string& description,
                            int targetScore, const Money& cost);
    void processLoan(LoanAgreement agreement);
    void addDonation(const Donation& donation);
    void addFeedback(const VisitorFeedback& feedback);
    AnalyticsReport generateAnalyticsReport(const std::string& reportId) const;

private:
    std::string name_;
    Address address_;
    std::vector<std::shared_ptr<Exhibit>> exhibits_;
    std::vector<ExhibitionHall> halls_;
    StorageVault vault_;
    SecuritySystem security_;
    std::vector<Exhibition> exhibitions_;
    RestorationLab restorationLab_;
    TicketOffice ticketOffice_;
    TourSchedule tourSchedule_;
    StaffDirectory staff_;
    BudgetAccount budget_;
    MuseumShop shop_;
    std::vector<LoanAgreement> loans_;
    std::vector<Donation> donations_;
    std::vector<VisitorFeedback> feedbacks_;
};

} // namespace museum
