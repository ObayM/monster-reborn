#include "../decomp.h"

static uint32_t CallVt2c_46ccb0(uint8_t *self)
{
    uint32_t vtbl = *(uint32_t *)(self + 0x10);
    uint32_t fn = *(uint32_t *)(vtbl + 0x2c);
    return CALL_THIS(fn, self + 0x10);
}

/* refreshes the active-slot globals from the current index and the container's capacity */
GAME_FN(0x46ccb0, THISCALL, void, sub_46ccb0, (uint8_t *self))
{
    uint8_t *base;
    int32_t cur;
    int32_t r;
    int32_t cnt;
    int32_t idx;
    uint32_t off;
    uint8_t *obj;
    uint32_t val;

    base = *(uint8_t **)(self + 0x228);
    cur = *(int32_t *)(base + 0x1a0);
    r = (int32_t)CallVt2c_46ccb0(self);
    if (cur >= r) {
        base = *(uint8_t **)(self + 0x228);
        if (*(uint32_t *)(base + 0xe4) != 0 &&
            (int32_t)((*(uint32_t *)(base + 0xe8) - *(uint32_t *)(base + 0xe4)) & 0xfffffff0u) > 0xa0) {
            cnt = 10;
        } else if (*(uint32_t *)(base + 0xe4) == 0) {
            cnt = 0;
        } else {
            cnt = (int32_t)(*(uint32_t *)(base + 0xe8) - *(uint32_t *)(base + 0xe4)) >> 4;
        }

        idx = *(int32_t *)(base + 0x1a0);
        r = (int32_t)CallVt2c_46ccb0(self);
        if (idx < (int32_t)((uint32_t)r + (uint32_t)cnt)) {
            base = *(uint8_t **)(self + 0x228);
            idx = *(int32_t *)(base + 0x1a0);
            r = (int32_t)CallVt2c_46ccb0(self);
            idx = idx - r;
            obj = *(uint8_t **)(base + 0x54);
            off = (uint32_t)idx << 4;
            val = FIELD(uint32_t, obj, off + 4);
            GAME_VAR(uint8_t, 0x5f339c) = 1;
            GAME_VAR(uint32_t, 0x5f3398) = val;

            base = *(uint8_t **)(self + 0x228);
            if (*(uint32_t *)(base + 0xbf4) != 0) {
                idx = *(int32_t *)(base + 0x1a0);
                r = (int32_t)CallVt2c_46ccb0(self);
                idx = idx - r;
                obj = *(uint8_t **)(base + 0x54);
                off = (uint32_t)idx << 4;
                val = FIELD(uint32_t, obj, off + 4);
                GAME_VAR(uint32_t, 0x5f33a0) = val;
            }
            return;
        }
    }

    base = *(uint8_t **)(self + 0x228);
    if (*(uint32_t *)(base + 0x54) != 0 &&
        ((*(uint32_t *)(base + 0x58) - *(uint32_t *)(base + 0x54)) & 0xfffffff0u) != 0) {
        GAME_VAR(uint32_t, 0x5f3398) = 0;
        GAME_VAR(uint32_t, 0x5f33a0) = 0;
    }
}
