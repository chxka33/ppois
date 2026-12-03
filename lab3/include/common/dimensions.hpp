#pragma once

namespace museum {

class Dimensions {
public:
    Dimensions() = default;
    Dimensions(double widthCm, double heightCm, double depthCm, double weightKg);

    double widthCm() const noexcept { return widthCm_; }
    double heightCm() const noexcept { return heightCm_; }
    double depthCm() const noexcept { return depthCm_; }
    double weightKg() const noexcept { return weightKg_; }

    double calculateVolumeM3() const;
    bool fitsInBox(const Dimensions& box) const;
    bool isOversized() const;

private:
    double widthCm_ = 0.0;
    double heightCm_ = 0.0;
    double depthCm_ = 0.0;
    double weightKg_ = 0.0;
};

} // namespace museum
