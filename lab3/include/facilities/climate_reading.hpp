#pragma once

#include <string>

namespace museum {

class ClimateReading {
public:
    ClimateReading() = default;
    ClimateReading(std::string timestamp, double temperatureC, double humidityPct, double luxLevel);

    const std::string& timestamp() const noexcept { return timestamp_; }
    double temperatureC() const noexcept { return temperatureC_; }
    double humidityPct() const noexcept { return humidityPct_; }
    double luxLevel() const noexcept { return luxLevel_; }

    bool isWithinRange(double minTemp, double maxTemp, double minHumidity, double maxHumidity) const;
    double calculateDeviationScore(double targetTemp, double targetHumidity) const;
    std::string formatTelemetry() const;

private:
    std::string timestamp_;
    double temperatureC_ = 20.0;
    double humidityPct_ = 50.0;
    double luxLevel_ = 150.0;
};

} // namespace museum
