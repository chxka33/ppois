#pragma once

#include "visitors/visitor.hpp"

#include <string>

namespace museum {

class AudioGuide {
public:
    AudioGuide() = default;
    AudioGuide(std::string deviceId, std::string language, int batteryPercent);

    const std::string& deviceId() const noexcept { return deviceId_; }
    const std::string& language() const noexcept { return language_; }
    int batteryPercent() const noexcept { return batteryPercent_; }
    const std::string& assignedVisitorId() const noexcept { return assignedVisitorId_; }
    bool isAvailable() const noexcept { return available_; }

    void assignToVisitor(const Visitor& visitor);
    void returnDevice(int batteryUsed);
    void recharge();
    bool needsCharging() const;

private:
    std::string deviceId_;
    std::string language_;
    int batteryPercent_ = 100;
    std::string assignedVisitorId_;
    bool available_ = true;
};

} // namespace museum
