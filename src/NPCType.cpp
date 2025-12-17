#include "NPC.h"

const char* type_name(NPCType t) {
    switch (t) {
        case NPCType::Orc: return "Orc";
        case NPCType::Bear: return "Bear";
        case NPCType::Squirrel: return "Squirrel";
        case NPCType::Druid: return "Druid";
        default: return "Unknown";
    }
}

NPCParams type_params(NPCType t) {
    switch (t) {
        case NPCType::Orc:      return {20, 10, 'O'};
        case NPCType::Squirrel: return {5,   5, 'S'};
        case NPCType::Bear:     return {5,  10, 'B'};
        case NPCType::Druid:    return {10, 10, 'D'};
        default:                return {1,   1, '?'};
    }
}
