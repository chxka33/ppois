#pragma once

#include "facilities/climate_sensor.hpp"
#include "facilities/display_case.hpp"
#include "exhibits/exhibit.hpp"

#include <string>
#include <vector>

namespace museum {

class ExhibitionHall {
public:
    ExhibitionHall() = default;
    ExhibitionHall(std::string hallId, std::string name, int floorNumber, int maxCapacity, ClimateSensor sensor);

    const std::string& hallId() const noexcept { return hallId_; }
    const std::string& name() const noexcept { return name_; }
    int floorNumber() const noexcept { return floorNumber_; }
    int maxCapacity() const noexcept { return maxCapacity_; }
    const std::vector<std::string>& currentExhibitIds() const noexcept { return currentExhibitIds_; }
    const ClimateSensor& sensor() const noexcept { return sensor_; }
    const std::vector<DisplayCase>& displayCases() const noexcept { return displayCases_; }

    void addDisplayCase(const DisplayCase& displayCase);
    void addExhibit(Exhibit& exhibit);
    void removeExhibit(const std::string& exhibitId);
    bool checkClimateCompliance() const;
    bool hasAvailableSpace() const;

private:
    std::string hallId_;
    std::string name_;
    int floorNumber_ = 1;
    int maxCapacity_ = 20;
    std::vector<std::string> currentExhibitIds_;
    ClimateSensor sensor_;
    std::vector<DisplayCase> displayCases_;
};

} // namespace museum
