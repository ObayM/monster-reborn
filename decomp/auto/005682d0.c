#include "../cards.h"

/* the player can use its effect from the hand */
GAME_FN(0x5682d0, CDECLCALL, uint32_t, Card_HasHandEffect, (uint32_t idx)) {
    uint32_t kind = KIND(idx);
    if (kind > KIND_THUNDER_DRAGON) {
        return kind == KIND_ARCANA_FORCE_XIV_THE_TEMPERANCE;
    }
    if (kind == KIND_KURIBOH || kind == KIND_COCOON_OF_EVOLUTION || kind == KIND_THUNDER_DRAGON) {
        return 1;
    }
    return 0;
}
