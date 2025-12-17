#include <gtest/gtest.h>
#include "Visitors.h"

TEST(FightRules, OrcKillsBear) {
    FightVisitor v;
    EXPECT_TRUE(v.can_kill(NPCType::Orc, NPCType::Bear));
}

TEST(FightRules, BearDoesNotKillOrc) {
    FightVisitor v;
    EXPECT_FALSE(v.can_kill(NPCType::Bear, NPCType::Orc));
}

TEST(FightRules, BearKillsSquirrel) {
    FightVisitor v;
    EXPECT_TRUE(v.can_kill(NPCType::Bear, NPCType::Squirrel));
}

TEST(FightRules, SquirrelKillsNobody) {
    FightVisitor v;
    EXPECT_FALSE(v.can_kill(NPCType::Squirrel, NPCType::Orc));
    EXPECT_FALSE(v.can_kill(NPCType::Squirrel, NPCType::Bear));
}
