#include "../decomp.h"

/* adjusts a movement position using a timestamp-like value and dispatches through the manager */
GAME_FN(0x43d4d0, THISCALL, uint32_t, sub_43d4d0, (uint8_t *self, uint32_t param_2, uint32_t param_3)) {
    uint16_t flags;
    uint64_t stamp;
    uint32_t stamp_lo, stamp_hi;
    uint32_t global_bit;
    uint16_t flags_now;
    uint32_t key;
    uint8_t *mgr;
    int32_t a = 0;
    int32_t b = 0;
    uint32_t slot;
    uint8_t *entries;
    int32_t raw;
    uint32_t mapped;
    uint8_t *obj50;
    uint8_t *arr60;
    uint8_t *obj;
    uint32_t *vt;
    uint32_t *arr28;
    uint32_t *ovt;
    uint32_t new_x, new_y;
    uint32_t result;

    if (*(uint32_t *)(self + 0xb8) == 0) {
        return 0;
    }

    flags = *(uint16_t *)(self + 0x24);
    stamp = CALL_CDECL64(0x45c280,
                         (uint32_t)(flags & 1),
                         (uint32_t)((flags >> 1) & 0x1f),
                         0);
    stamp_lo = (uint32_t)stamp;
    stamp_hi = (uint32_t)(stamp >> 32);

    global_bit = (~(uint32_t)GAME_VAR(uint8_t, 0xa54e5c)) & 1;
    flags_now = *(uint16_t *)(self + 0x24);
    key = ((global_bit ^ ((~(uint32_t)flags_now) & 1)) + 1) * 3;

    mgr = (uint8_t *)GAME_VAR(uint32_t, 0x5f3024);

    entries = *(uint8_t **)(mgr + 0x8);
    raw = *(int32_t *)(entries + key * 8 + 4);

    if (raw == 0) {
        obj50 = *(uint8_t **)(mgr + 0x50);
        vt = *(uint32_t **)obj50;
        slot = key;
        CALL_THIS(vt[0], obj50, (uint32_t)&slot);
        mapped = slot;

        vt = *(uint32_t **)mgr;
        CALL_THIS(vt[2], mgr, mapped, 0xffffffffu);

        arr28 = *(uint32_t **)(mgr + 0x28);
        arr28[mapped] = 0;

        arr60 = *(uint8_t **)(mgr + 0x60);
        obj = *(uint8_t **)(arr60 + mapped * 8 + 4);
        ovt = *(uint32_t **)obj;
        CALL_THIS(ovt[14], obj, (uint32_t)&a, (uint32_t)&b);

        mgr = (uint8_t *)GAME_VAR(uint32_t, 0x5f3024);
        a = a / 2;
        b = b / 2;
    }
    else {
        a = raw / 1000;
        b = raw % 1000;
    }

    new_x = param_2 + ((uint32_t)a - stamp_lo);
    new_y = param_3 + ((uint32_t)b - stamp_hi);

    obj50 = *(uint8_t **)(mgr + 0x50);
    vt = *(uint32_t **)obj50;
    slot = key;
    CALL_THIS(vt[0], obj50, (uint32_t)&slot);
    mapped = slot;

    vt = *(uint32_t **)mgr;
    CALL_THIS(vt[2], mgr, mapped, 0xffffffffu);

    arr28 = *(uint32_t **)(mgr + 0x28);
    arr28[mapped] = 0;

    arr60 = *(uint8_t **)(mgr + 0x60);
    obj = *(uint8_t **)(arr60 + mapped * 8 + 4);
    ovt = *(uint32_t **)obj;
    result = CALL_THIS(ovt[27], obj, new_x, new_y);

    return result != 0;
}
