#include "action/ActionGroup.hpp"
#include <array>
#include <cstddef>

namespace adas {
namespace {
struct ForwardAction { void operator()(PoseHandler& p) const noexcept { p.Forward(); } };
struct BackwardAction { void operator()(PoseHandler& p) const noexcept { p.Backward(); } };
struct TurnLeftAction { void operator()(PoseHandler& p) const noexcept { p.TurnLeft(); } };
struct ReverseTurnLeftAction { void operator()(PoseHandler& p) const noexcept { p.TurnRight(); } };
struct TurnRightAction { void operator()(PoseHandler& p) const noexcept { p.TurnRight(); } };
struct ReverseTurnRightAction { void operator()(PoseHandler& p) const noexcept { p.TurnLeft(); } };
struct BeFastAction { void operator()(PoseHandler& p) const noexcept { p.Fast(); } };
struct BeReverseAction { void operator()(PoseHandler& p) const noexcept { p.Reverse(); } };
}  // namespace

void ActionGroup::PushAction(ActionType action) { actions.push_back(action); }

void ActionGroup::DoOperate(PoseHandler& poseHandler) const noexcept
{
    using Action = void (*)(PoseHandler&);
    static const std::array<Action, 8> operations{{
        [](PoseHandler& p) { ForwardAction{}(p); },
        [](PoseHandler& p) { BackwardAction{}(p); },
        [](PoseHandler& p) { TurnLeftAction{}(p); },
        [](PoseHandler& p) { ReverseTurnLeftAction{}(p); },
        [](PoseHandler& p) { TurnRightAction{}(p); },
        [](PoseHandler& p) { ReverseTurnRightAction{}(p); },
        [](PoseHandler& p) { BeFastAction{}(p); },
        [](PoseHandler& p) { BeReverseAction{}(p); },
    }};
    for (const auto action : actions) {
        operations[static_cast<std::size_t>(action)](poseHandler);
    }
}
}  // namespace adas
