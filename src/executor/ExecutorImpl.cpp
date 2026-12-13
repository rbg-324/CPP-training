#include "executor/ExecutorImpl.hpp"
#include "command/CmderFactory.hpp"
#include <new>

namespace adas {
Executor* Executor::NewExecutor(const Pose& initialPose, VehicleType vehicleType) noexcept
{
    return new (std::nothrow) ExecutorImpl(initialPose, vehicleType);
}

ExecutorImpl::ExecutorImpl(const Pose& initialPose, VehicleType vehicleType) noexcept
    : poseHandler(initialPose, vehicleType) {}

void ExecutorImpl::Execute(const std::string& commands)
{
    const auto cmders = Singleton<CmderFactory>::Instance().GetCmders(commands);
    for (const auto& cmder : cmders) {
        cmder(poseHandler).DoOperate(poseHandler);
    }
}

Pose ExecutorImpl::Query() const noexcept { return poseHandler.Query(); }
}  // namespace adas
