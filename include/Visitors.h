#pragma once
#include "NPC.h"

class FightVisitor {
public:
    bool can_kill(NPCType killerType, NPCType victimType) const;
};
