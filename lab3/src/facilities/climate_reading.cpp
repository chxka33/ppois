#include "facilities/climate_reading.hpp"

#include <cmath>
#include <sstream>
#include <utility>

namespace museum {

ClimateReading::ClimateReading(std::string timestamp, double temperatureC, double humidityPct, double luxLevel)
    : timestamp_(std::move(timestamp)),
      temperatureC_(temperatureC),
      humidityPct_(humidityPct),
      luxLevel_(luxLevel) {}

bool ClimateReading::isWithinRange(double minTemp, double maxTemp, double minHumidity, double maxHumidity) const {
    return temperatureC_ >= minTemp && temperatureC_ <= maxTemp &&
           humidityPct_ >= minHumidity && humidityPct_ <= maxHumidity;
}

double ClimateReading::calculateDeviationScore(double targetTemp, double targetHumidity) const {
    return std::abs(temperatureC_ - targetTemp) + std::abs(humidityPct_ - targetHumidity);
}

std::string ClimateReading::formatTelemetry() const {
    std::ostringstream stream;
    stream << "[" << timestamp_ << "] T=" << temperatureC_ << "C, H=" << humidityPct_ << "%, L=" << luxLevel_ << "lx";
    return stream.str();
}

} // namespace museum
