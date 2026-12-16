#pragma once

namespace house {
class Camera {
public:
    static constexpr float kDefaultDistance = 19.0F;

    void reset();
    void orbit(float deltaX, float deltaY);
    void pan(float deltaX, float deltaY);
    void zoom(float steps);
    void apply() const;

    float distance() const noexcept { return distance_; }

    float orthographicHalfHeight(float baseHalfHeight) const noexcept {
        return baseHalfHeight * distance_ / kDefaultDistance;
    }

private:
    float azimuth_ = 142.0F;
    float elevation_ = 24.0F;
    float distance_ = kDefaultDistance;
    float targetX_ = 0.0F;
    float targetY_ = 3.0F;
    float targetZ_ = -0.8F;
};
}  // namespace house
