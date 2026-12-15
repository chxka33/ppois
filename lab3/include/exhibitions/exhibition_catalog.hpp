#pragma once

#include "exhibits/exhibit.hpp"
#include "common/money.hpp"

#include <string>
#include <vector>

namespace museum {

class ExhibitionCatalog {
public:
    ExhibitionCatalog() = default;
    ExhibitionCatalog(std::string catalogId, std::string exhibitionId, std::string language, Money printPrice);

    const std::string& catalogId() const noexcept { return catalogId_; }
    const std::string& exhibitionId() const noexcept { return exhibitionId_; }
    const std::vector<std::string>& entries() const noexcept { return entries_; }
    const std::string& language() const noexcept { return language_; }
    const Money& printPrice() const noexcept { return printPrice_; }

    void addEntry(const Exhibit& exhibit);
    void removeEntry(const std::string& exhibitId);
    Money calculatePrintCost(int copies) const;
    std::string generateTableOfContents() const;

private:
    std::string catalogId_;
    std::string exhibitionId_;
    std::vector<std::string> entries_;
    std::string language_;
    Money printPrice_;
};

} // namespace museum
