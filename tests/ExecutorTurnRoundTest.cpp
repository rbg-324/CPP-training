#include "Executor.hpp"
#include "PoseEq.hpp"
#include <gtest/gtest.h>
#include <iostream>
#include <memory>

namespace adas {
namespace {
void Check(const Executor& executor, const Pose& expected)
{
    const auto actual = executor.Query();
    std::cout << "  actual=(" << actual.x << ',' << actual.y << ',' << actual.heading
              << "), expected=(" << expected.x << ',' << expected.y << ',' << expected.heading << ")" << std::endl;
    EXPECT_TRUE(actual == expected);
}
void RunCase(const char* commands, const Pose& expected, char heading = 'E')
{
    const std::unique_ptr<Executor> executor(Executor::NewExecutor({0, 0, heading}));
    ASSERT_NE(nullptr, executor);
    executor->Execute(commands);
    Check(*executor, expected);
}
}
TEST(TurnRoundTest, NormalLeftForwardLeft)
{
    std::cout << "TR 01: TR from E; left -> forward 1 -> left" << std::endl;
    RunCase("TR", {0, 1, 'W'});
}
TEST(TurnRoundTest, FastAddsForwardBeforeTurning)
{
    std::cout << "TR 02: FTR from E; forward 1 -> left -> forward 1 -> left" << std::endl;
    RunCase("FTR", {1, 1, 'W'});
}
TEST(TurnRoundTest, ReverseIgnoresTurnRound)
{
    std::cout << "TR 03: BTR from E; TR ignored while reversing" << std::endl;
    RunCase("BTR", {0, 0, 'E'});
}
TEST(TurnRoundTest, FastReverseAlsoIgnoresTurnRound)
{
    std::cout << "TR 04: BFTR from E; reverse takes priority over fast" << std::endl;
    RunCase("BFTR", {0, 0, 'E'});
}
TEST(TurnRoundTest, WorksInFourHeadings)
{
    std::cout << "TR 05: TR from E/N/W/S; move to the left and face opposite" << std::endl;
    const Pose targets[]{{0,1,'W'}, {-1,0,'S'}, {0,-1,'E'}, {1,0,'N'}};
    const char headings[]{'E','N','W','S'};
    for (int i=0; i<4; ++i) { SCOPED_TRACE(headings[i]); RunCase("TR", targets[i], headings[i]); }
}
TEST(TurnRoundTest, ParsesAdjacentTurnRoundCommands)
{
    std::cout << "TR 06: TRTR from E; two turn rounds restore (0,0,E)" << std::endl;
    RunCase("TRTR", {0, 0, 'E'});
}
TEST(TurnRoundTest, PreservesOrderInMixedCommands)
{
    std::cout << "TR 07: MTRM from E; expect (0,1,W)" << std::endl;
    RunCase("MTRM", {0, 1, 'W'});
}
TEST(TurnRoundTest, UsesCurrentStateAcrossCalls)
{
    std::cout << "TR 08: F | TR | BTR | BFM; states persist and can be cancelled" << std::endl;
    const std::unique_ptr<Executor> executor(Executor::NewExecutor({0,0,'E'}));
    ASSERT_NE(nullptr, executor);
    executor->Execute("F"); executor->Execute("TR"); Check(*executor, {1,1,'W'});
    executor->Execute("BTR"); Check(*executor, {1,1,'W'});
    executor->Execute("BFM"); Check(*executor, {0,1,'W'});
}
}  // namespace adas
