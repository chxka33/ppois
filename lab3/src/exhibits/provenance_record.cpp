#include "exhibits/provenance_record.hpp"
#include "exceptions/invalid_exhibit_data_exception.hpp"

#include <utility>

namespace museum {

ProvenanceRecord::ProvenanceRecord(std::string acquisitionDate, std::string previousOwner,
                                   std::string acquisitionMethod, bool verified, std::string documentRef)
    : acquisitionDate_(std::move(acquisitionDate)),
      previousOwner_(std::move(previousOwner)),
      acquisitionMethod_(std::move(acquisitionMethod)),
      verified_(verified),
      documentRef_(std::move(documentRef)) {}

bool ProvenanceRecord::verifyChain() const {
    return verified_ && !documentRef_.empty() && !previousOwner_.empty();
}

void ProvenanceRecord::markVerified(const std::string& documentRef) {
    if (documentRef.empty()) {
        throw InvalidExhibitDataException("Document reference required to verify provenance");
    }
    documentRef_ = documentRef;
    verified_ = true;
}

std::string ProvenanceRecord::summarizeOrigin() const {
    const std::string statusText = verified_ ? "verified" : "unverified";
    return acquisitionMethod_ + " from " + previousOwner_ + " on " + acquisitionDate_ + " [" + statusText + "]";
}

} // namespace museum
