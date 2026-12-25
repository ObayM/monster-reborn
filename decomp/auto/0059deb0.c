#include "../decomp.h"

/* dispatches a 16-bit card value through the associated table handler */
GAME_FN(0x59deb0, CDECLCALL, uint32_t, Card_Dispatch_59deb0, (uint16_t *card, uint32_t arg)) {
    int32_t idx = (int32_t)CALL(Card_FindIndex, (uint32_t)*card);
    if (idx < 0) {
        return 0;
    }

    uint32_t entry = 0x5ed0acu + ((uint32_t)idx * 3u) * 8u;
    uint32_t fn = *(uint32_t *)(uintptr_t)entry;
    if (fn == 0) {
        return 0;
    }

    return CALL_CDECL(fn, card, arg) & 0xffffu;
}
