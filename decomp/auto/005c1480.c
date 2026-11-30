#include "../decomp.h"

/* looks up a type-2 handle in a table; returns the global entry at 0xa538a4 or NULL */
GAME_FN(0x5c1480, CDECLCALL, uint32_t, sub_5c1480, (uint32_t *handle, uint32_t arg2)) {
    uint32_t v = *handle;
    uint32_t slot;
    uint32_t limit;
    if ((v & 0xf0000000) != 0x20000000) {
        return 0;
    }
    limit = CALL_CDECL(0x5c15b0);
    if ((v & 0xfffffff) >= limit) {
        return 0;
    }
    if (GAME_VAR(uint32_t, 0xa538a8) == *handle && GAME_VAR(uint32_t, 0xa538ac) != 0) {
        uint32_t obj = GAME_VAR(uint32_t, 0xa538ac);
        uint32_t fn = ((uint32_t *)*(uint32_t *)obj)[7];
        if ((uint8_t)CALL_THIS(fn, obj) != 0) {
            return 0xa538a4;
        }
    }
    slot = 0xa538a4;
    if ((uint8_t)CALL_CDECL(0x5c1500, &slot, arg2) == 0) {
        return 0;
    }
    GAME_VAR(uint32_t, 0xa538bc) = *handle;
    return 0xa538a4;
}
