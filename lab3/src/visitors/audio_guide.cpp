#include "visitors/audio_guide.hpp"
#include "exceptions/visitor_not_found_exception.hpp"

#include <algorithm>
#include <utility>

namespace museum {

namespace {
constexpr int kMinBatteryPercent = 0;
constexpr int kMaxBatteryPercent = 100;
constexpr int kLowBatteryThreshold = 20;
} // namespace

AudioGuide::AudioGuide(std::string deviceId, std::string language, int batteryPercent)
    : deviceId_(std::move(deviceId)),
      language_(std::move(language)),
      batteryPercent_(std::clamp(batteryPercent, kMinBatteryPercent, kMaxBatteryPercent)) {}

void AudioGuide::assignToVisitor(const Visitor& visitor) {
    if (!available_ || needsCharging()) {
        throw VisitorNotFoundException("Audio guide is unavailable or needs charging", deviceId_);
    }
    assignedVisitorId_ = visitor.visitorId();
    available_ = false;
}

void AudioGuide::returnDevice(int batteryUsed) {
    batteryPercent_ = std::max(kMinBatteryPercent, batteryPercent_ - std::max(0, batteryUsed));
    assignedVisitorId_.clear();
    available_ = true;
}

void AudioGuide::recharge() {
    batteryPercent_ = kMaxBatteryPercent;
}

bool AudioGuide::needsCharging() const {
    return batteryPercent_ < kLowBatteryThreshold;
}

} // namespace museum
