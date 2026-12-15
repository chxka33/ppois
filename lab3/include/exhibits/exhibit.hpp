#pragma once

#include "exhibits/author.hpp"
#include "exhibits/condition_report.hpp"
#include "common/dimensions.hpp"
#include "exhibits/historical_period.hpp"
#include "exhibits/material.hpp"
#include "common/money.hpp"
#include "exhibits/provenance_record.hpp"

#include <string>

namespace museum {

enum class ExhibitStatus {
    InStorage,
    OnDisplay,
    InRestoration,
    OnLoan
};

class Exhibit {
public:
    Exhibit(std::string inventoryId, std::string title, int creationYear, Money estimatedValue,
            Dimensions dimensions, Material material, HistoricalPeriod period, Author author,
            ProvenanceRecord provenance, ConditionReport condition);
    virtual ~Exhibit() = default;

    const std::string& inventoryId() const noexcept { return inventoryId_; }
    const std::string& title() const noexcept { return title_; }
    int creationYear() const noexcept { return creationYear_; }
    const Money& estimatedValue() const noexcept { return estimatedValue_; }
    const Dimensions& dimensions() const noexcept { return dimensions_; }
    const Material& material() const noexcept { return material_; }
    const HistoricalPeriod& period() const noexcept { return period_; }
    const Author& author() const noexcept { return author_; }
    const ProvenanceRecord& provenance() const noexcept { return provenance_; }
    const ConditionReport& condition() const noexcept { return condition_; }
    ExhibitStatus status() const noexcept { return status_; }

    void assignToDisplay();
    void moveToStorage();
    void sendToRestoration();
    void markOnLoan();
    void updateCondition(const ConditionReport& report);
    Money calculateInsuranceValue() const;
    bool isEligibleForLoan() const;

private:
    std::string inventoryId_;
    std::string title_;
    int creationYear_ = 0;
    Money estimatedValue_;
    Dimensions dimensions_;
    Material material_;
    HistoricalPeriod period_;
    Author author_;
    ProvenanceRecord provenance_;
    ConditionReport condition_;
    ExhibitStatus status_ = ExhibitStatus::InStorage;
};

} // namespace museum
