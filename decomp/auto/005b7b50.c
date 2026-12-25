#include "../decomp.h"

/* Tests a state flag and optional callback, updates packed state if the callback succeeds. */
GAME_FN(0x5b7b50, CDECLCALL, uint32_t, sub_5b7b50, (void)) {
    uint32_t idx = GAME_VAR(uint8_t, 0xa577fa) & 1;
    uint32_t flags = idx ? GAME_VAR(uint32_t, 0xa57174) : GAME_VAR(uint32_t, Player_State);

    if ((flags & 0x800000u) != 0)
        return 1;

    uint32_t edx = GAME_VAR(uint32_t, 0xa579a0) & 0xff;
    uint32_t fn = ((const uint32_t *)0x5efb50)[edx];
    if (fn == 0)
        return 1;

    if (CALL_CDECL(fn) != 0) {
        GAME_VAR(uint8_t, 0xa579a2) = 0;
        GAME_VAR(uint8_t, 0xa579a1) = 0;

        uint8_t low = GAME_VAR(uint8_t, 0xa579a0);
        uint8_t x = (uint8_t)((uint8_t)(low + 1) ^ low);
        GAME_VAR(uint8_t, 0xa579a0) = (uint8_t)(low ^ x);
    }

    return 0;
}
