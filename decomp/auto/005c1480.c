#include "../decomp.h"

/* validates a type-2 handle and looks it up via the global slot at 0xa538a4 */
GAME_FN(0x5c1480, CDECLCALL, uint32_t, sub_5c1480, (uint32_t *handle, uint32_t arg2)) {
    uint32_t *h = handle;
    uint32_t a2 = arg2;
    uint32_t v = *h;
    uint32_t limit;
    uint32_t obj;
    uint32_t vt;
    uint32_t fn;
    uint32_t *slot;

    if ((v & 0xf0000000u) != 0x20000000u) {
        return 0;
    }

    limit = CALL_CDECL(0x5c15b0);
    if ((v & 0x0fffffffu) >= limit) {
        return 0;
    }

    if (GAME_VAR(uint32_t, 0xa538a8) == *h && GAME_VAR(uint32_t, 0xa538ac) != 0) {
        obj = GAME_VAR(uint32_t, 0xa538ac);
        vt = *(uint32_t *)obj;
        fn = *(uint32_t *)(vt + 0x1c);
        if ((uint8_t)CALL_THIS(fn, obj) != 0) {
            return 0xa538a4u;
        }
    }

    slot = (uint32_t *)((uint8_t *)guest_frame() + 8);
    *slot = 0xa538a4u;
    if ((uint8_t)CALL_CDECL(0x5c1500, slot, a2) == 0) {
        return 0;
    }

    GAME_VAR(uint32_t, 0xa538bc) = *h;
    return 0xa538a4u;
}
