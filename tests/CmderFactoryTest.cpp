#include "command/CmderFactory.hpp"
#include <gtest/gtest.h>
#include <iostream>

namespace adas {
TEST(CmderFactoryTest, ReusesOneInstance)
{
    std::cout << "Factory 01: repeated requests reuse the same factory" << std::endl;
    EXPECT_EQ(&Singleton<CmderFactory>::Instance(), &Singleton<CmderFactory>::Instance());
}
TEST(CmderFactoryTest, PreservesOrderAndSkipsUnknownCharacters)
{
    std::cout << "Factory 02: M?LM -> (1,1,N); unknown character skipped" << std::endl;
    PoseHandler pose({0, 0, 'E'});
    const auto cmders = Singleton<CmderFactory>::Instance().GetCmders("M?LM");
    ASSERT_EQ(3u, cmders.size());
    for (const auto& cmder : cmders) cmder(pose).DoOperate(pose);
    EXPECT_EQ(1, pose.Query().x);
    EXPECT_EQ(1, pose.Query().y);
    EXPECT_EQ('N', pose.Query().heading);
}
TEST(CmderFactoryTest, EmptyInputProducesNoCommands)
{
    std::cout << "Factory 03: empty input produces no commands" << std::endl;
    EXPECT_TRUE(Singleton<CmderFactory>::Instance().GetCmders("").empty());
}
}  // namespace adas
