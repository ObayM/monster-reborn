#include "../decomp.h"

/* Checks a mode flag, allocates an object, and passes it to a registration function. */
GAME_FN(0x403b70, CDECLCALL, uint32_t, sub_403b70, (uint32_t param_1)) {
    uint32_t expected = (~(uint32_t)GAME_VAR(uint8_t, 0xa54e5c)) & 1u;
    uint32_t obj;

    if (param_1 != expected) {
        return expected;
    }

    obj = CALL_CDECL(0x54a1d0, 0xbc);
    if (obj != 0) {
        uint32_t v = CALL_THIS(0x4166f0, obj, 0x5eb5c0, 0x10000030, 1);
        return CALL_CDECL(0x44bad0, v);
    }

    return CALL_CDECL(0x44bad0, 0);
}
