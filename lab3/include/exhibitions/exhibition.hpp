#pragma once

#include "exhibits/exhibit.hpp"
#include "facilities/exhibition_hall.hpp"

#include <string>
#include <vector>

namespace museum {

class Exhibition {
public:
    Exhibition() = default;
    Exhibition(std::string exhibitionId, std::string title, std::string theme,
               std::string startDate, std::string endDate);

    const std::string& exhibitionId() const noexcept { return exhibitionId_; }
    const std::string& title() const noexcept { return title_; }
    const std::string& theme() const noexcept { return theme_; }
    const std::string& startDate() const noexcept { return startDate_; }
    const std::string& endDate() const noexcept { return endDate_; }
    const std::vector<std::string>& hallIds() const noexcept { return hallIds_; }
    const std::vector<std::string>& featuredExhibitIds() const noexcept { return featuredExhibitIds_; }
    bool isActive() const noexcept { return isActive_; }

    void assignHall(const ExhibitionHall& hall);
    void addFeaturedExhibit(const Exhibit& exhibit);
    void openExhibition();
    void closeExhibition();
    bool isRunningOnDate(const std::string& date) const;

private:
    std::string exhibitionId_;
    std::string title_;
    std::string theme_;
    std::string startDate_;
    std::string endDate_;
    std::vector<std::string> hallIds_;
    std::vector<std::string> featuredExhibitIds_;
    bool isActive_ = false;
};

} // namespace museum
