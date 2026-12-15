#include "common/dimensions.hpp"

namespace museum {

namespace {
constexpr double kCmPerMeter = 100.0;
constexpr double kOversizedDimensionCm = 250.0;
constexpr double kOversizedWeightKg = 500.0;
} // namespace

Dimensions::Dimensions(double widthCm, double heightCm, double depthCm, double weightKg)
    : widthCm_(widthCm), heightCm_(heightCm), depthCm_(depthCm), weightKg_(weightKg) {}

double Dimensions::calculateVolumeM3() const {
    return (widthCm_ / kCmPerMeter) * (heightCm_ / kCmPerMeter) * (depthCm_ / kCmPerMeter);
}

bool Dimensions::fitsInBox(const Dimensions& box) const {
    return widthCm_ <= box.widthCm_ && heightCm_ <= box.heightCm_ && depthCm_ <= box.depthCm_ &&
           weightKg_ <= box.weightKg_;
}

bool Dimensions::isOversized() const {
    return widthCm_ > kOversizedDimensionCm || heightCm_ > kOversizedDimensionCm ||
           depthCm_ > kOversizedDimensionCm || weightKg_ > kOversizedWeightKg;
}

} // namespace museum
