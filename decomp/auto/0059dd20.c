#include "../decomp.h"

/* counts how many of 11 registered per-value callbacks accept a card and selector byte */
GAME_FN(0x59dd20, CDECLCALL, int32_t, Card_TestCallbacks_59dd20, (uint16_t *card, uint32_t sel)) {
    int32_t idx = (int32_t)CALL_CDECL(0x59dbe0, (uint32_t)(*card));
    if (idx < 0)
        return 0;
    uint32_t fn = *(uint32_t *)(0x5ed0b0 + idx * 0x18);
    if (fn == 0)
        return 0;

    int32_t count = 0;
    uint32_t low = sel & 0xff;
    for (uint32_t i = 0; i <= 10; i++) {
        uint32_t arg = (uint32_t)(((i & 0xff) << 8) | low);
        if (CALL_CDECL(fn, card, arg) != 0)
            count++;
    }
    return count;
}
