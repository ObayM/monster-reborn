#include "../decomp.h"

/* Advances a small global state machine, either initializing on state 0 or updating the object on state 1. */
GAME_FN(0x5938d0, CDECLCALL, uint32_t, StateStep_5938d0, (uint8_t *obj)) {
    uint8_t state = GAME_VAR(uint8_t, 0xa55c8e);

    if (state == 0) {
        uint32_t mode = obj[2] & 1u;
        (void)CALL_CDECL(0x5bcf00, mode, 0xffffu, 0u);

        uint8_t cur = GAME_VAR(uint8_t, 0xa55c8e);
        uint8_t diff = (uint8_t)((uint8_t)(cur + 1) ^ cur);
        GAME_VAR(uint16_t, 0xa55c8e) ^= (uint16_t)diff;
        return 0;
    }

    if (state == 1) {
        uint16_t value = GAME_VAR(uint16_t, 0xa57822);
        uint32_t lo = (uint8_t)value;
        uint32_t hi = (uint8_t)(value >> 8);

        uint32_t converted = CALL_CDECL(0x56f690, lo, hi);
        uint32_t result = CALL_CDECL(0x5be050, converted);

        (void)CALL_CDECL(0x577b30, lo, hi);

        FIELD(uint16_t, obj, 4) &= 0x1fffu;
        (void)CALL_CDECL(0x592a50, obj, result);
        return 1;
    }

    return 0;
}
