#pragma once

#include <string>

namespace museum {

class Material {
public:
    Material() = default;
    Material(std::string name, int fragilityLevel, double idealTempC, double idealHumidityPct);

    const std::string& name() const noexcept { return name_; }
    int fragilityLevel() const noexcept { return fragilityLevel_; }
    double idealTempC() const noexcept { return idealTempC_; }
    double idealHumidityPct() const noexcept { return idealHumidityPct_; }

    bool isSensitiveToHumidity() const;
    bool matchesConditions(double tempC, double humidityPct, double tolerance = 3.0) const;
    bool requiresSpecialHandling() const;

private:
    std::string name_;
    int fragilityLevel_ = 1;
    double idealTempC_ = 20.0;
    double idealHumidityPct_ = 50.0;
};

} // namespace museum
