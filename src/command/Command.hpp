#pragma once
#include "action/ActionGroup.hpp"

namespace adas {
inline ActionType Movement(const PoseHandler& p) noexcept
{
    return p.IsReverse() ? ActionType::BACKWARD_1_STEP_ACTION : ActionType::FORWARD_1_STEP_ACTION;
}
class MoveCommand final {
public:
    ActionGroup operator()(const PoseHandler& p) const
    {
        ActionGroup group;
        if (p.IsFast()) group.PushAction(Movement(p));
        group.PushAction(Movement(p));
        return group;
    }
};
class TurnLeftCommand final {
public:
    ActionGroup operator()(const PoseHandler& p) const
    {
        ActionGroup group;
        if (p.IsFast()) group.PushAction(Movement(p));
        group.PushAction(p.IsReverse() ? ActionType::REVERSE_TURNLEFT_ACTION : ActionType::TURNLEFT_ACTION);
        return group;
    }
};
class TurnRightCommand final {
public:
    ActionGroup operator()(const PoseHandler& p) const
    {
        ActionGroup group;
        if (p.IsFast()) group.PushAction(Movement(p));
        group.PushAction(p.IsReverse() ? ActionType::REVERSE_TURNRIGHT_ACTION : ActionType::TURNRIGHT_ACTION);
        return group;
    }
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
