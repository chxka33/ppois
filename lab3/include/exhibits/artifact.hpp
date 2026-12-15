#pragma once

#include "exhibits/exhibit.hpp"

#include <string>

namespace museum {

class Artifact : public Exhibit {
public:
    Artifact(std::string inventoryId, std::string title, int creationYear, Money estimatedValue,
             Dimensions dimensions, Material material, HistoricalPeriod period, Author author,
             ProvenanceRecord provenance, ConditionReport condition,
             std::string excavationSite, std::string culture, bool authenticityCertified);

    const std::string& excavationSite() const noexcept { return excavationSite_; }
    const std::string& culture() const noexcept { return culture_; }
    bool authenticityCertified() const noexcept { return authenticityCertified_; }

    void certifyAuthenticity(const std::string& documentRef);
    void linkToSite(const std::string& newSite);
    int assessFragility() const;

private:
    std::string excavationSite_;
    std::string culture_;
    bool authenticityCertified_ = false;
};

} // namespace museum
