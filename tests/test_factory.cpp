#include <gtest/gtest.h>
#include "Factory.h"

TEST(Factory, CreatesValidNPC) {
    NPCFactory factory(123);

    NPC n = factory.make_random(1, 100, 100);

    EXPECT_GE(n.x, 0);
    EXPECT_LT(n.x, 100);
    EXPECT_GE(n.y, 0);
    EXPECT_LT(n.y, 100);
    EXPECT_TRUE(n.alive);
}
