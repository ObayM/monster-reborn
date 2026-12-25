#include "../types/duel.h"

/* the usual monsters that can stand in for any fusion material */
GAME_FN(0x568580, CDECLCALL, uint32_t, Card_IsFusionSubstitute, (uint32_t card)) {
    uint32_t kind = CALL(Card_Kind, card) & 0xffff;
    if ((int32_t)kind <= 0x10c) {
        if (kind == KIND_VERSAGO_THE_DESTROYER || kind == KIND_GODDESS_WITH_THE_THIRD_EYE
            || kind == KIND_ELEMENTAL_HERO_PRISMA)
            return 1;
        return 0;
    }
    if (kind == KIND_PROTO_CYBER_DRAGON)
        return 1;
    return 0;
}
