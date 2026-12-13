#pragma once
#include "Executor.hpp"
#include "vehicle/VehiclePolicy.hpp"
#include <cstddef>

namespace adas {
class PoseHandler final {
public:
    explicit PoseHandler(const Pose& initialPose,
                         VehicleType vehicleType = VehicleType::Normal) noexcept;
    PoseHandler(const PoseHandler&) = delete;
    PoseHandler& operator=(const PoseHandler&) = delete;

    void Forward() noexcept;
    void Backward() noexcept;
    void TurnLeft() noexcept;
    void TurnRight() noexcept;
    void Fast() noexcept;
    void Reverse() noexcept;
    bool IsFast() const noexcept;
    bool IsReverse() const noexcept;
    VehiclePolicy GetVehiclePolicy() const noexcept;
    Pose Query() const noexcept;

private:
    void Turn(std::size_t offset) noexcept;

    Pose pose;
    VehiclePolicy vehiclePolicy;
    bool fast{false};
    bool reverse{false};
};
}  // namespace adas
