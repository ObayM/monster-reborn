#include "../types/duel.h"

/* material number index a fusion monster is made from */
GAME_FN(0x5918c0, CDECLCALL, uint16_t, Fusion_GetMaterial, (uint32_t card_id, uint32_t material)) {
    uint32_t kind = CALL(Card_Kind, card_id);
    if ((uint16_t)kind >= KIND_BLUE_EYES_BABY_DRAGON) {
        kind += 0xf830;
    }
    uint32_t which = material & 0xffff;
    uint16_t *pairs = (uint16_t *)&Fusion_Pairs;

    for (uint32_t i = 0; i < 52; i++) {
        uint16_t *pair = pairs + i * 3;
        if ((uint16_t)kind == pair[0]) {
            if (which == 0) {
                return CALL(Card_FromKind, pair[1]);
            }
            if (which == 1) {
                return CALL(Card_FromKind, pair[2]);
            }
        }
    }

    uint16_t *triples = (uint16_t *)&Fusion_Triples;
    for (uint32_t i = 0; i < 3; i++) {
        uint16_t *triple = triples + i * 4;
        if ((uint16_t)kind == triple[0]) {
            if (which == 0) {
                return CALL(Card_FromKind, triple[1]);
            }
            if (which == 1) {
                return CALL(Card_FromKind, triple[2]);
            }
            if (which == 2) {
                return CALL(Card_FromKind, triple[3]);
            }
        }
    }

    return 0;
}
