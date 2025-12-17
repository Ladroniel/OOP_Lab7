#include <gtest/gtest.h>
#include "NPC.h"

TEST(NPCParams, OrcParams) {
    auto p = type_params(NPCType::Orc);
    EXPECT_EQ(p.move_dist, 20);
    EXPECT_EQ(p.kill_dist, 10);
    EXPECT_EQ(p.symbol, 'O');
}

TEST(NPCParams, BearParams) {
    auto p = type_params(NPCType::Bear);
    EXPECT_EQ(p.move_dist, 5);
    EXPECT_EQ(p.kill_dist, 10);
    EXPECT_EQ(p.symbol, 'B');
}

TEST(NPCParams, SquirrelParams) {
    auto p = type_params(NPCType::Squirrel);
    EXPECT_EQ(p.move_dist, 5);
    EXPECT_EQ(p.kill_dist, 5);
    EXPECT_EQ(p.symbol, 'S');
}
