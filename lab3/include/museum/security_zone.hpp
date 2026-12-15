#pragma once

#include <string>

namespace museum {

class SecurityZone {
public:
    SecurityZone() = default;
    SecurityZone(std::string zoneId, std::string name, int accessLevel);

    const std::string& zoneId() const noexcept { return zoneId_; }
    const std::string& name() const noexcept { return name_; }
    int accessLevel() const noexcept { return accessLevel_; }
    bool isAlarmArmed() const noexcept { return alarmArmed_; }
    int incidentCount() const noexcept { return incidentCount_; }

    void armZone();
    void disarmZone(int clearanceLevel);
    void triggerAlarm();
    bool verifyAccess(int clearanceLevel) const;

private:
    std::string zoneId_;
    std::string name_;
    int accessLevel_ = 1;
    bool alarmArmed_ = true;
    int incidentCount_ = 0;
};

} // namespace museum
