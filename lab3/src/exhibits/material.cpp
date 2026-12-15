#include "exhibits/material.hpp"

#include <algorithm>
#include <cmath>
#include <utility>

namespace museum {

namespace {
constexpr int kMinFragilityLevel = 1;
constexpr int kMaxFragilityLevel = 5;
constexpr int kHighFragilityThreshold = 4;
constexpr double kSensitiveHumidityThreshold = 45.0;
} // namespace

Material::Material(std::string name, int fragilityLevel, double idealTempC, double idealHumidityPct)
    : name_(std::move(name)),
      fragilityLevel_(std::clamp(fragilityLevel, kMinFragilityLevel, kMaxFragilityLevel)),
      idealTempC_(idealTempC),
      idealHumidityPct_(idealHumidityPct) {}

bool Material::isSensitiveToHumidity() const {
    return idealHumidityPct_ <= kSensitiveHumidityThreshold || fragilityLevel_ >= kHighFragilityThreshold;
}

bool Material::matchesConditions(double tempC, double humidityPct, double tolerance) const {
    return std::abs(tempC - idealTempC_) <= tolerance && std::abs(humidityPct - idealHumidityPct_) <= tolerance;
}

bool Material::requiresSpecialHandling() const {
    return fragilityLevel_ >= kHighFragilityThreshold;
}

} // namespace museum
