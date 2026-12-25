#include "../types/duel.h"

/* whether the computer would rather set this card face down than summon it face up */
GAME_FN(0x5ae220, CDECLCALL, uint32_t, Cpu_LikesFaceDown, (uint32_t card)) {
    if (CALL(Card_HasFlipEffect, card, 0xffffffff) != 0) {
        return 1;
    }
    uint16_t kind = CALL(Card_Kind, card) & 0xffff;
    if (kind > KIND_ANCIENT_LAMP) {
        return kind == KIND_RARE_METAL_DRAGON;
    }
    return kind == KIND_ANCIENT_LAMP || kind == KIND_BLAST_SPHERE || kind == KIND_KISEITAI;
}
