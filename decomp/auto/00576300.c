#include "../decomp.h"

/* leaves only the places this card can do something to */
GAME_FN(0x576300, CDECLCALL, uint32_t, Field_KeepAffected, (uint32_t a, uint32_t mask, uint32_t c)) {
    uint32_t result = 0;
    int32_t i, j;
    for (i = 0; i < 2; i++) {
        int32_t sh = i << 4;
        for (j = 0; j < 11; j++, sh++) {
            uint32_t bit = 1u << (sh & 31);
            if (mask & bit) {
                if (CALL(Card_CanPlay, a, i, j, c) != 0) {
                    result |= bit;
                }
            }
        }
    }
    return result;
}
