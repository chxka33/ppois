#include "exhibitions/exhibition_catalog.hpp"
#include "exceptions/insufficient_funds_exception.hpp"

#include <algorithm>
#include <sstream>
#include <utility>

namespace museum {

ExhibitionCatalog::ExhibitionCatalog(std::string catalogId, std::string exhibitionId, std::string language,
                                     Money printPrice)
    : catalogId_(std::move(catalogId)),
      exhibitionId_(std::move(exhibitionId)),
      language_(std::move(language)),
      printPrice_(std::move(printPrice)) {}

void ExhibitionCatalog::addEntry(const Exhibit& exhibit) {
    entries_.push_back(exhibit.inventoryId() + " - " + exhibit.title());
}

void ExhibitionCatalog::removeEntry(const std::string& exhibitId) {
    const auto it = std::remove_if(entries_.begin(), entries_.end(), [&exhibitId](const std::string& entry) {
        return entry.rfind(exhibitId + " - ", 0) == 0;
    });
    entries_.erase(it, entries_.end());
}

Money ExhibitionCatalog::calculatePrintCost(int copies) const {
    if (copies < 0) {
        throw InsufficientFundsException("Catalog copy count cannot be negative", catalogId_);
    }
    return Money(printPrice_.amount() * static_cast<double>(copies), printPrice_.currency(),
                 printPrice_.exchangeRateToRub());
}

std::string ExhibitionCatalog::generateTableOfContents() const {
    std::ostringstream stream;
    stream << "Catalog " << catalogId_ << " (" << language_ << "):\n";
    for (std::size_t idx = 0; idx < entries_.size(); ++idx) {
        stream << (idx + 1) << ". " << entries_[idx] << "\n";
    }
    return stream.str();
}

} // namespace museum
