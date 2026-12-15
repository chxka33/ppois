#include "facilities/climate_sensor.hpp"
#include "exceptions/climate_violation_exception.hpp"

#include <utility>

namespace museum {

ClimateSensor::ClimateSensor(std::string sensorId, std::string zoneName, double minTempC, double maxTempC,
                             double minHumidityPct, double maxHumidityPct)
    : sensorId_(std::move(sensorId)),
      zoneName_(std::move(zoneName)),
      minTempC_(minTempC),
      maxTempC_(maxTempC),
      minHumidityPct_(minHumidityPct),
      maxHumidityPct_(maxHumidityPct) {}

void ClimateSensor::recordReading(const ClimateReading& reading) {
    lastReading_ = reading;
    if (detectAnomaly()) {
        throw ClimateViolationException("Climate reading out of safe bounds", zoneName_);
    }
}

bool ClimateSensor::detectAnomaly() const {
    return !lastReading_.isWithinRange(minTempC_, maxTempC_, minHumidityPct_, maxHumidityPct_);
}

void ClimateSensor::calibrateThresholds(double minTemp, double maxTemp, double minHumidity, double maxHumidity) {
    if (minTemp >= maxTemp || minHumidity >= maxHumidity) {
        throw ClimateViolationException("Invalid calibration thresholds", sensorId_);
    }
    minTempC_ = minTemp;
    maxTempC_ = maxTemp;
    minHumidityPct_ = minHumidity;
    maxHumidityPct_ = maxHumidity;
}

} // namespace museum
