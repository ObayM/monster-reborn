#include "../decomp.h"

GAME_FN(0x5bdd50, CDECLCALL, int32_t, Deck_CountCard, (uint32_t index, uint32_t value)) {
    uint32_t off = index * 0xe2u;
    uint32_t count;
    int32_t result = 0;
    uint16_t v = (uint16_t)value;

    count = *(uint16_t *)(ADDR(Deck_MainCount) + off);
    if (count != 0) {
        uint16_t *p = (uint16_t *)(ADDR(Deck_Main) + off);
        do {
            if (*p == v)
                result++;
            p++;
            count--;
        } while (count != 0);
    }

    count = *(uint16_t *)(ADDR(Deck_FusionCount) + off);
    if (count != 0) {
        uint16_t *p = (uint16_t *)(ADDR(Deck_Fusion) + off);
        do {
            if (*p == v)
                result++;
            p++;
            count--;
        } while (count != 0);
    }

    return result;
}
