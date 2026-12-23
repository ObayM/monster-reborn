#include "../decomp.h"

/* Updates a bitfield in the shared config word, copies data, then refreshes config state */
GAME_FN(0x5bcd60, CDECLCALL, uint32_t, sub_5bcd60,
        (uint32_t param1, uint32_t param2, uint32_t param3, uint32_t param4)) {
    int32_t count = (int32_t)param4;
    uint32_t bytes;
    uint32_t old;
    uint32_t value;

    if (count > 8) {
        count = 8;
    }

    old = GAME_VAR(uint32_t, 0xa57810);
    value = ((((param2 & 0x3f) << 1) | (param1 & 1)) << 2) | (old & 0xfe03);
    GAME_VAR(uint16_t, 0xa57810) = (uint16_t)value;

    bytes = (uint32_t)count * 2u;
    CALL_CDECL(0x5bde10, 0xa57812, param3, bytes);
    return CALL_CDECL(0x5bccc0);
}
