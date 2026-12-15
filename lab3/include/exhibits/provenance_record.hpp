#pragma once

#include <string>

namespace museum {

class ProvenanceRecord {
public:
    ProvenanceRecord() = default;
    ProvenanceRecord(std::string acquisitionDate, std::string previousOwner, std::string acquisitionMethod,
                     bool verified, std::string documentRef);

    const std::string& acquisitionDate() const noexcept { return acquisitionDate_; }
    const std::string& previousOwner() const noexcept { return previousOwner_; }
    const std::string& acquisitionMethod() const noexcept { return acquisitionMethod_; }
    bool isVerified() const noexcept { return verified_; }
    const std::string& documentRef() const noexcept { return documentRef_; }

    bool verifyChain() const;
    void markVerified(const std::string& documentRef);
    std::string summarizeOrigin() const;

private:
    std::string acquisitionDate_;
    std::string previousOwner_;
    std::string acquisitionMethod_;
    bool verified_ = false;
    std::string documentRef_;
};

} // namespace museum
