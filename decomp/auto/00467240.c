#include "../decomp.h"

/* runs a sequence of three per-array passes, dispatching each 16-byte element's +0x50 field to one of three handlers */
GAME_FN(0x467240, THISCALL, uint32_t, DeckTable_StoreDeck, (uint32_t *self)) {
    uint32_t idx;
    CALL(Deck_Clear);
    idx = 0;
    do {
        uint8_t *vec = (uint8_t *)self + (idx + 2) * 0x10;
        int j = 0;
        uint32_t edi = 0;
        for (;;) {
            uint32_t base = *(uint32_t *)(vec + 4);
            int count;
            if (base == 0) {
                count = 0;
            } else {
                count = (int32_t)(*(uint32_t *)(vec + 8) - base) >> 4;
            }
            if (j >= count) break;
            if (idx == 0) {
                uint32_t p = *(uint32_t *)(*(uint32_t *)((uint8_t *)self + 0x24) + edi + 4);
                CALL(Deck_AddCard, *(uint32_t *)(p + 0x50));
            } else if (idx == 1) {
                uint32_t p = *(uint32_t *)(*(uint32_t *)((uint8_t *)self + 0x34) + edi + 4);
                CALL(SideDeck_AddCard, *(uint32_t *)(p + 0x50));
            } else if (idx == 2) {
                uint32_t p = *(uint32_t *)(*(uint32_t *)((uint8_t *)self + 0x44) + edi + 4);
                CALL(FusionDeck_AddCard, *(uint32_t *)(p + 0x50));
            }
            j++;
            edi += 0x10;
        }
        idx++;
    } while ((int32_t)idx < 3);
    return 0;
}
