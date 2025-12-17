#include "Visitors.h"

bool FightVisitor::can_kill(NPCType killerType, NPCType victimType) const {
    if (killerType == NPCType::Orc) {
        return victimType == NPCType::Orc || victimType == NPCType::Bear;
    }
    if (killerType == NPCType::Bear) {
        return victimType == NPCType::Squirrel;
    }
    return false;
}
