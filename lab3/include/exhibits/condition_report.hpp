#pragma once

#include <string>

namespace museum {

class ConditionReport {
public:
    ConditionReport() = default;
    ConditionReport(std::string inspectionDate, std::string inspectorName, int scoreOutOf10,
                    std::string notes, bool needsRestoration);

    const std::string& inspectionDate() const noexcept { return inspectionDate_; }
    const std::string& inspectorName() const noexcept { return inspectorName_; }
    int scoreOutOf10() const noexcept { return scoreOutOf10_; }
    const std::string& notes() const noexcept { return notes_; }
    bool needsRestoration() const noexcept { return needsRestoration_; }

    std::string evaluateUrgency() const;
    void degradeScore(int delta, const std::string& reason);
    void approveForDisplay(int updatedScore, const std::string& inspector);

private:
    std::string inspectionDate_;
    std::string inspectorName_;
    int scoreOutOf10_ = 10;
    std::string notes_;
    bool needsRestoration_ = false;
};

} // namespace museum
