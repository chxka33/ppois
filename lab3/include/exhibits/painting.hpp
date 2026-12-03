#pragma once

#include "exhibits/exhibit.hpp"

#include <string>

namespace museum {

class Painting : public Exhibit {
public:
    Painting(std::string inventoryId, std::string title, int creationYear, Money estimatedValue,
             Dimensions dimensions, Material material, HistoricalPeriod period, Author author,
             ProvenanceRecord provenance, ConditionReport condition,
             std::string medium, std::string canvasType, bool isFramed);

    const std::string& medium() const noexcept { return medium_; }
    const std::string& canvasType() const noexcept { return canvasType_; }
    bool isFramed() const noexcept { return isFramed_; }

    std::string assessVarnishState() const;
    bool requiresUvFilter() const;
    void prepareFrameForTransit();

private:
    std::string medium_;
    std::string canvasType_;
    bool isFramed_ = true;
};

} // namespace museum
