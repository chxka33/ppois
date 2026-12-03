#pragma once

#include "common/dimensions.hpp"
#include "exhibits/exhibit.hpp"

#include <string>

namespace museum {

class DisplayCase {
public:
    DisplayCase() = default;
    DisplayCase(std::string caseId, bool hasUvGlass, bool isClimateSealed, Dimensions maxDimensions);

    const std::string& caseId() const noexcept { return caseId_; }
    bool hasUvGlass() const noexcept { return hasUvGlass_; }
    bool isClimateSealed() const noexcept { return isClimateSealed_; }
    const std::string& occupiedByExhibitId() const noexcept { return occupiedByExhibitId_; }

    bool canFitExhibit(const Exhibit& exhibit) const;
    void placeExhibit(const Exhibit& exhibit);
    void clearCase();

private:
    std::string caseId_;
    bool hasUvGlass_ = true;
    bool isClimateSealed_ = true;
    Dimensions maxDimensions_;
    std::string occupiedByExhibitId_;
};

} // namespace museum
