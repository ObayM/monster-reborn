#include "../decomp.h"

static int32_t Sar32_480c60(int32_t x, unsigned n) {
    uint32_t u = (uint32_t)x;
    if (n == 0) return x;
    if (x < 0) return (int32_t)((u >> n) | (~0u << (32 - n)));
    return (int32_t)(u >> n);
}

/* positions a stage sprite and draws it through one of the game's sprite/device objects */
GAME_FN(0x480c60, THISCALL, void, sub_480c60, (uint8_t *self, uint8_t *arg)) {
    uint8_t *argp = arg;
    uint32_t stack_18 = 0;
    int32_t stack_14 = 0;
    int32_t stack_10 = 0;

    int32_t id = (int32_t)FIELD(uint32_t, self, 0xa0);
    if (id == -1) return;

    uint32_t bit = (~(uint32_t)GAME_VAR(uint8_t, Duel_Seats)) & 1u;
    uint32_t flag = (FIELD(uint32_t, self, 0x9c) == bit) ? 1u : 0u;

    if (id >= 6) {
        int32_t pos = (int32_t)FIELD(uint32_t, self, 0xa4);
        int32_t base = 0x24 - (int32_t)flag * 10;
        int32_t ebp_val = base;
        uint32_t ebx_ang = 0;

        if (pos < 0x40) {
            ebx_ang = (0x40u - (uint32_t)pos) * 2u;
        } else if (pos > 0x140) {
            if (pos >= 0x180) {
                uint8_t *vt = (uint8_t *)FIELD(uint32_t, self + 0x10, 0);
                FIELD(uint32_t, self, 0xa0) = 0xffffffffu;
                CALL_THIS(FIELD(uint32_t, vt, 0x14), self + 0x10, 0x7fffffffu);
                return;
            }
            ebx_ang = (0x140u - (uint32_t)pos) * 2u;
            ebp_val = base + 9;
        } else {
            int32_t q = (pos - 0x40) / 16;
            if (q >= 8) q = 8;
            ebp_val = base + q + 1;
            ebx_ang = 0;
        }

        if (ebp_val > base) {
            uint8_t *vt = (uint8_t *)FIELD(uint32_t, self + 0x10, 0);
            CALL_THIS(FIELD(uint32_t, vt, 0xc), self + 0x10, (uint32_t)(ebp_val - 1));
        }

        int32_t center = GAME_VAR(int32_t, 0x5db570);
        stack_18 = (uint32_t)ebp_val;

        {
            uint8_t *mgr = (uint8_t *)FIELD(uint32_t, self, 0x60);
            uint8_t *mgr_vt = (uint8_t *)FIELD(uint32_t, mgr, 0);
            CALL_THIS(FIELD(uint32_t, mgr_vt, 0), mgr, (uint32_t)&stack_18);
        }

        uint32_t idx = stack_18;
        {
            uint8_t *obj10 = self + 0x10;
            uint8_t *vt = (uint8_t *)FIELD(uint32_t, obj10, 0);
            CALL_THIS(FIELD(uint32_t, vt, 8), obj10, idx, 0xffffffffu);

            uint32_t *arr = (uint32_t *)FIELD(uint32_t, self, 0x38);
            arr[idx] = 0;

            uint8_t *entries = (uint8_t *)FIELD(uint32_t, self, 0x70);
            uint8_t *cur = (uint8_t *)FIELD(uint32_t, entries, idx * 8u + 4u);
            CALL(Sprite_DrawSkewed, (uint32_t)argp, (uint32_t)cur, (uint32_t)center, 300u, ebx_ang);
        }
        return;
    }

    int32_t pos = (int32_t)FIELD(uint32_t, self, 0xa4);
    uint8_t *obj10 = self + 0x10;
    uint8_t *cur;

    stack_18 = (uint32_t)id + flag * 6u;
    {
        uint8_t *mgr = (uint8_t *)FIELD(uint32_t, self, 0x60);
        uint8_t *mgr_vt = (uint8_t *)FIELD(uint32_t, mgr, 0);
        CALL_THIS(FIELD(uint32_t, mgr_vt, 0), mgr, (uint32_t)&stack_18);
    }

    uint32_t idx = stack_18;
    {
        uint8_t *vt = (uint8_t *)FIELD(uint32_t, obj10, 0);
        CALL_THIS(FIELD(uint32_t, vt, 8), obj10, idx, 0xffffffffu);

        uint32_t *arr = (uint32_t *)FIELD(uint32_t, self, 0x38);
        arr[idx] = 0;

        uint8_t *entries = (uint8_t *)FIELD(uint32_t, self, 0x70);
        cur = (uint8_t *)FIELD(uint32_t, entries, idx * 8u + 4u);

        uint8_t *cur_vt = (uint8_t *)FIELD(uint32_t, cur, 0);
        CALL_THIS(FIELD(uint32_t, cur_vt, 0x38), cur, (uint32_t)&stack_14, (uint32_t)&stack_10);
    }

    int32_t center = GAME_VAR(int32_t, 0x5db570);

    if (pos < 0x40) {
        uint32_t tindex = ((uint32_t)pos * 2u) & 0x1ffu;
        int32_t tbl = ((const int32_t *)0xa52ee8)[tindex];
        int32_t sh = Sar32_480c60(tbl, 10);
        uint32_t angle = (uint32_t)pos * 3u;
        uint32_t y = 300u - (uint32_t)(stack_10 / 2);
        uint32_t x1 = ((uint32_t)center - (uint32_t)(stack_14 / 2)) - (uint32_t)sh;
        uint32_t x2 = ((uint32_t)center - (uint32_t)(stack_14 / 2)) + (uint32_t)sh;

        {
            uint8_t *vt = (uint8_t *)FIELD(uint32_t, argp, 0);
            CALL_THIS(FIELD(uint32_t, vt, 0x10), argp, (uint32_t)cur, x1, y, angle, 0, 0, 0);
        }
        {
            uint8_t *vt = (uint8_t *)FIELD(uint32_t, argp, 0);
            CALL_THIS(FIELD(uint32_t, vt, 0x10), argp, (uint32_t)cur, x2, y, angle, 0, 0, 0);
        }
        return;
    }

    if (pos > 0x80) {
        if (pos < 0x100) {
            uint32_t tindex = ((uint32_t)pos - 0x80u) & 0x1ffu;
            int32_t tbl = ((const int32_t *)0xa52ee8)[tindex];
            int32_t sh = Sar32_480c60(tbl, 8);
            uint32_t y = 300u - (uint32_t)(stack_10 / 2);
            uint32_t x = (uint32_t)center - (uint32_t)(stack_14 / 2);
            uint8_t *vt = (uint8_t *)FIELD(uint32_t, argp, 0);
            CALL_THIS(FIELD(uint32_t, vt, 0x10), argp, (uint32_t)cur, x, y, (uint32_t)sh, 0, 0, 0);
            return;
        }

        uint8_t *vt = (uint8_t *)FIELD(uint32_t, obj10, 0);
        FIELD(uint32_t, self, 0xa0) = 0xffffffffu;
        CALL_THIS(FIELD(uint32_t, vt, 0x14), obj10, 0x7fffffffu);
        return;
    }

    int32_t div8 = (pos - 0x40) / 8;
    if (id == 3 && div8 < 7) {
        stack_18 = flag * 7u + (uint32_t)div8 + 0xcu;
        {
            uint8_t *mgr = (uint8_t *)FIELD(uint32_t, self, 0x60);
            uint8_t *mgr_vt = (uint8_t *)FIELD(uint32_t, mgr, 0);
            CALL_THIS(FIELD(uint32_t, mgr_vt, 0), mgr, (uint32_t)&stack_18);
        }

        uint32_t sidx = stack_18;
        {
            uint8_t *vt = (uint8_t *)FIELD(uint32_t, obj10, 0);
            CALL_THIS(FIELD(uint32_t, vt, 8), obj10, sidx, 0xffffffffu);

            uint32_t *arr = (uint32_t *)FIELD(uint32_t, self, 0x38);
            arr[sidx] = 0;

            uint8_t *entries = (uint8_t *)FIELD(uint32_t, self, 0x70);
            uint8_t *cur2 = (uint8_t *)FIELD(uint32_t, entries, sidx * 8u + 4u);

            uint32_t y = 300u - (uint32_t)(stack_10 / 2);
            uint32_t x = (uint32_t)center - (uint32_t)(stack_14 / 2);
            uint8_t *avt = (uint8_t *)FIELD(uint32_t, argp, 0);
            CALL_THIS(FIELD(uint32_t, avt, 8), argp, (uint32_t)cur2, x, y, 0, 0, 0);
        }
        return;
    }

    uint32_t y = 300u - (uint32_t)(stack_10 / 2);
    uint32_t x = (uint32_t)center - (uint32_t)(stack_14 / 2);
    uint32_t ret;

    {
        uint8_t *avt = (uint8_t *)FIELD(uint32_t, argp, 0);
        ret = CALL_THIS(FIELD(uint32_t, avt, 8), argp, (uint32_t)cur, x, y, 0, 0, 0);
    }

    int16_t prod16 = (int16_t)((int8_t)(uint8_t)(uint32_t)pos * (int8_t)0xfe);
    uint32_t prod_eax = (ret & 0xffff0000u) | (uint16_t)prod16;

    uint32_t vtable_arg = FIELD(uint32_t, argp, 0);
    *(uint32_t *)((uint8_t *)guest_frame() + 0x30) = vtable_arg;
    uint32_t vtable_loaded = *(uint32_t *)((uint8_t *)guest_frame() + 0x30);

    CALL_THIS(FIELD(uint32_t, (uint8_t *)vtable_loaded, 0xb0), argp, (uint32_t)cur, x, y, prod_eax, 0, 0, 0);
}
