#include "executor/ExecutorImpl.hpp"
#include "command/CmderFactory.hpp"
#include <new>

namespace adas {
Executor* Executor::NewExecutor(const Pose& initialPose) noexcept
{
    return new (std::nothrow) ExecutorImpl(initialPose);
}

ExecutorImpl::ExecutorImpl(const Pose& initialPose) noexcept : poseHandler(initialPose) {}

void ExecutorImpl::Execute(const std::string& commands)
{
    const auto cmders = Singleton<CmderFactory>::Instance().GetCmders(commands);
    for (const auto& cmder : cmders) {
        cmder(poseHandler).DoOperate(poseHandler);
    }
}

Pose ExecutorImpl::Query() const noexcept { return poseHandler.Query(); }
}  // namespace adas
