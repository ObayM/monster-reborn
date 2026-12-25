#include "../decomp.h"

/* Delays based on flags in the object; returns zero (16-bit return zero-extended by caller). */
GAME_FN(0x585130, CDECLCALL, uint16_t, sub_585130, (uint32_t param)) {
    uint8_t *p = (uint8_t *)param;

    if ((p[4] & 4) == 0) {
        uint32_t bit = p[2] & 1;
        CALL(Player_TakeDamage, 1 - bit, 1000);
        bit = p[2] & 1;
        CALL(Player_TakeDamage, bit, 500);
    }
    return 0;
}
