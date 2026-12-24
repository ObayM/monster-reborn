#include "../decomp.h"

/* reads a player-zone state value, extracts flags, and posts event 0x8e */
GAME_FN(0x5758a0, CDECLCALL, uint32_t, sub_5758a0, (uint32_t param1, uint32_t param2, uint32_t param3)) {
    uint32_t state = *(uint32_t *)CALL_CDECL(0x5700f0, param1, 0xb, param2);

    uint32_t bit12 = (state >> 12) & 1;
    uint8_t bl = (uint8_t)(((uint8_t)param1 & 1) | 0x16);
    uint8_t lowFlags = (uint8_t)(bit12 | 0x1a);
    uint32_t arg3 = ((uint32_t)(param3 == 0) << 8) | lowFlags;
    uint8_t high = (uint8_t)(((((state >> 24) & 0x7f) << 1) + bit12));
    uint32_t arg2 = ((uint32_t)high << 8) | bl;

    return CALL_CDECL(0x5b9170, 0x8e, arg2, arg3, 0);
}
