#include "action/ActionGroup.hpp"
#include <gtest/gtest.h>
#include <iostream>

namespace adas {
TEST(ActionGroupTest, ExecutesActionsInOrder)
{
    std::cout << "Actions 01: forward,left,forward,left from E -> (1,1,W)" << std::endl;
    PoseHandler p({0, 0, 'E'});
    ActionGroup({ActionType::FORWARD_1_STEP_ACTION, ActionType::TURNLEFT_ACTION,
                 ActionType::FORWARD_1_STEP_ACTION, ActionType::TURNLEFT_ACTION}).DoOperate(p);
    EXPECT_EQ(1, p.Query().x); EXPECT_EQ(1, p.Query().y); EXPECT_EQ('W', p.Query().heading);
}
TEST(ActionGroupTest, EmptyGroupDoesNothing)
{
    std::cout << "Actions 02: empty group keeps (3,-4,S)" << std::endl;
    PoseHandler p({3, -4, 'S'}); ActionGroup{}.DoOperate(p);
    EXPECT_EQ(3, p.Query().x); EXPECT_EQ(-4, p.Query().y); EXPECT_EQ('S', p.Query().heading);
}
TEST(ActionGroupTest, CoversEightAtomicOperations)
{
    std::cout << "Actions 03: all eight actions; pose restored, F/B enabled" << std::endl;
    PoseHandler p({0, 0, 'E'});
    ActionGroup({ActionType::FORWARD_1_STEP_ACTION, ActionType::BACKWARD_1_STEP_ACTION,
                 ActionType::TURNLEFT_ACTION, ActionType::REVERSE_TURNLEFT_ACTION,
                 ActionType::TURNRIGHT_ACTION, ActionType::REVERSE_TURNRIGHT_ACTION,
                 ActionType::BE_FAST_ACTION, ActionType::BE_REVERSE_ACTION}).DoOperate(p);
    EXPECT_EQ(0, p.Query().x); EXPECT_EQ(0, p.Query().y); EXPECT_EQ('E', p.Query().heading);
    EXPECT_TRUE(p.IsFast()); EXPECT_TRUE(p.IsReverse());
}
}  // namespace adas
