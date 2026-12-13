#pragma once
#include "action/ActionGroup.hpp"

namespace adas {
inline ActionType Movement(const PoseHandler& p) noexcept
{
    return p.IsReverse() ? ActionType::BACKWARD_1_STEP_ACTION : ActionType::FORWARD_1_STEP_ACTION;
}
inline void AddMovement(ActionGroup& group, const PoseHandler& p, unsigned count)
{
    for (unsigned i = 0; i < count; ++i) group.PushAction(Movement(p));
}
class MoveCommand final {
public:
    ActionGroup operator()(const PoseHandler& p) const
    {
        ActionGroup group;
        const auto repeats = p.IsFast() ? 2u : 1u;
        AddMovement(group, p, p.GetVehiclePolicy().moveSteps * repeats);
        return group;
    }
};
inline ActionGroup BuildTurn(const PoseHandler& p, bool left)
{
    ActionGroup group;
    const auto policy = p.GetVehiclePolicy();
    AddMovement(group, p, policy.stepsBeforeTurn + (p.IsFast() ? 1u : 0u));
    const auto turn = left
        ? (p.IsReverse() ? ActionType::REVERSE_TURNLEFT_ACTION : ActionType::TURNLEFT_ACTION)
        : (p.IsReverse() ? ActionType::REVERSE_TURNRIGHT_ACTION : ActionType::TURNRIGHT_ACTION);
    group.PushAction(turn);
    AddMovement(group, p, policy.stepsAfterTurn);
    return group;
}
class TurnLeftCommand final {
public:
    ActionGroup operator()(const PoseHandler& p) const { return BuildTurn(p, true); }
};
class TurnRightCommand final {
public:
    ActionGroup operator()(const PoseHandler& p) const { return BuildTurn(p, false); }
};
class FastCommand final {
public:
    ActionGroup operator()(const PoseHandler&) const { return {ActionType::BE_FAST_ACTION}; }
};
class ReverseCommand final {
public:
    ActionGroup operator()(const PoseHandler&) const { return {ActionType::BE_REVERSE_ACTION}; }
};
class TurnRoundCommand final {
public:
    ActionGroup operator()(const PoseHandler& p) const
    {
        if (p.IsReverse()) return {};
        ActionGroup group;
        if (p.IsFast()) group.PushAction(ActionType::FORWARD_1_STEP_ACTION);
        group.PushAction(ActionType::TURNLEFT_ACTION);
        group.PushAction(ActionType::FORWARD_1_STEP_ACTION);
        group.PushAction(ActionType::TURNLEFT_ACTION);
        return group;
    }
};
}  // namespace adas
