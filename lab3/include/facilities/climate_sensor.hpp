#pragma once

#include "facilities/climate_reading.hpp"

#include <string>

namespace museum {

class ClimateSensor {
public:
    ClimateSensor() = default;
    ClimateSensor(std::string sensorId, std::string zoneName, double minTempC, double maxTempC,
                  double minHumidityPct, double maxHumidityPct);

    const std::string& sensorId() const noexcept { return sensorId_; }
    const std::string& zoneName() const noexcept { return zoneName_; }
    const ClimateReading& lastReading() const noexcept { return lastReading_; }

    void recordReading(const ClimateReading& reading);
    bool detectAnomaly() const;
    void calibrateThresholds(double minTemp, double maxTemp, double minHumidity, double maxHumidity);

private:
    std::string sensorId_;
    std::string zoneName_;
    double minTempC_ = 18.0;
    double maxTempC_ = 22.0;
    double minHumidityPct_ = 45.0;
    double maxHumidityPct_ = 55.0;
    ClimateReading lastReading_;
};

} // namespace museum
