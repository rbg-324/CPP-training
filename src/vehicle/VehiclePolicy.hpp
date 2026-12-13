#pragma once
#include "Executor.hpp"

namespace adas {
struct VehiclePolicy {
    unsigned moveSteps;
    unsigned stepsBeforeTurn;
    unsigned stepsAfterTurn;
};
inline VehiclePolicy PolicyFor(VehicleType type) noexcept
{
    switch (type) {
        case VehicleType::Bus:       return {1, 1, 0};
        case VehicleType::SportsCar: return {2, 0, 1};
        default:                    return {1, 0, 0};
    }
}
}  // namespace adas
