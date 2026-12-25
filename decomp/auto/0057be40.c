#include "../decomp.h"

/* validates a firing/target request against the per-side/index tables and the active list */
GAME_FN(0x57be40, CDECLCALL, uint32_t, sub_57be40, (int32_t param_1, uint32_t param_2)) {
    uint32_t side;
    uint32_t idx;
    uint32_t off;
    uint16_t flags;
    int32_t count;
    int32_t i;
    uint8_t t;
    uint16_t w;

    side = param_2 & 0xff;
    idx = (param_2 >> 8) & 0xff;
    off = (param_2 & 1) * 0xd44 + idx * 0x90;

    if ((*(uint16_t *)(Place_Card + off) & 0xfff) == 0) {
        return 0;
    }
    if (side == ((*(uint8_t *)((uint8_t *)param_1 + 2)) & 1)) {
        return 0;
    }
    if ((int32_t)idx >= 5) {
        return 0;
    }

    flags = *(uint16_t *)(Place_Flags + off);
    if (flags & 2) {
        return 0;
    }
    if (!(flags & 1)) {
        return 0;
    }

    if (CALL(Place_CanBeTargeted, side, idx) == 0) {
        return 0;
    }

    count = (int32_t)((GAME_VAR(uint32_t, Trigger_State) >> 8) & 0x7f);
    if (count <= 0) {
        return 0;
    }

    for (i = 0; i < count; i++) {
        t = *(uint8_t *)(Trigger_Kinds + (uint32_t)i);
        if (t != 8 && t != 7) {
            continue;
        }
        w = *(uint16_t *)(Trigger_Places + (uint32_t)i * 4);
        if (side != ((w >> 8) & 1)) {
            continue;
        }
        if (idx != ((w >> 9) & 0xf)) {
            continue;
        }
        if (w & 0x4000) {
            continue;
        }
        if (w & 0x2000) {
            return 1;
        }
    }
    return 0;
}
