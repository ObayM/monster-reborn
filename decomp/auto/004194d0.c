#include "../decomp.h"

/* acquire a slot index through two virtual calls on obj, then clear its entry in obj->+0x28 */
static uint32_t Slot_Acquire_4194d0(uint8_t *obj, uint32_t idx0) {
    volatile uint32_t idx = idx0;
    uint8_t *sub = (uint8_t *)FIELD(uint32_t, obj, 0x50);
    CALL_THIS(FIELD(uint32_t, (uint8_t *)FIELD(uint32_t, sub, 0), 0), sub, (uint32_t)(uintptr_t)&idx);
    CALL_THIS(FIELD(uint32_t, (uint8_t *)FIELD(uint32_t, obj, 0), 8), obj, idx, 0xffffffffu);
    ((uint32_t *)FIELD(uint32_t, obj, 0x28))[idx] = 0;
    return idx;
}

static uint32_t Slot_Tex_4194d0(uint8_t *obj, uint32_t idx) {
    return ((uint32_t *)FIELD(uint32_t, obj, 0x60))[idx * 2 + 1];
}

static uint32_t Cfg_4194d0(uint32_t off) {
    uint8_t *g = (uint8_t *)GAME_VAR(uint32_t, 0x5f33ec);
    uint8_t *c = (uint8_t *)FIELD(uint32_t, g, 8);
    return FIELD(uint32_t, c, off);
}

static void DrawSlot_4194d0(uint8_t *param, uint32_t tex, uint32_t x, uint32_t y) {
    CALL_THIS(FIELD(uint32_t, (uint8_t *)FIELD(uint32_t, param, 0), 0x50), param, tex, x, y, 0, 0x100);
}

/* draws the sliding gauge/arrows for a unit and updates its smoothed positions */
GAME_FN(0x4194d0, THISCALL, void, sub_4194d0, (uint8_t *self, uint32_t param_)) {
    uint8_t *param = (uint8_t *)param_;
    uint8_t *sb = self + 0xac;
    uint32_t flags = FIELD(uint16_t, self, 0x24);
    int32_t cnt = (int32_t)(((flags >> 1) & 0x1f) + ((flags >> 6) & 0xff));
    uint32_t out[3];

    if (cnt > 10) {
        FIELD(uint32_t, self, 0x4c) = CALL_CDECL(0x4027b0, FIELD(uint32_t, self, 0x10)) & 0xffff;
        FIELD(uint32_t, self, 0x50) = CALL_CDECL(0x402800, FIELD(uint32_t, self, 0x10)) & 0xffff;
        return;
    }
    if ((flags & 0x3e) ||
        ((((GAME_VAR(uint8_t, 0xa54e5c) ^ flags) & 1) != 0) && !(flags & 0x8000))) {
        FIELD(uint32_t, self, 0x4c) = CALL_CDECL(0x4027b0, FIELD(uint32_t, self, 0x10)) & 0xffff;
        FIELD(uint32_t, self, 0x50) = CALL_CDECL(0x402800, FIELD(uint32_t, self, 0x10)) & 0xffff;
        goto done;
    }
    CALL_CDECL(0x56dd30, flags & 1, (uint32_t)cnt, (uint32_t)(uintptr_t)out);
    if (FIELD(uint32_t, self, 0x10) != (out[0] & 0xffff)) goto done;

    {
        int32_t x = (int32_t)out[1], y = (int32_t)out[2];
        int32_t old4c = FIELD(int32_t, self, 0x4c);
        int32_t dx = x - old4c;
        int32_t old50 = FIELD(int32_t, self, 0x50);
        int32_t dy = y - old50;
        int32_t t = (int32_t)((uint32_t)(old4c - x) * 7u);
        int32_t newx = x + ((t + ((t >> 31) & 7)) >> 3);
        FIELD(int32_t, self, 0x4c) = newx;
        t = (int32_t)((uint32_t)(old50 - y) * 7u);
        int32_t newy = y + ((t + ((t >> 31) & 7)) >> 3);
        FIELD(int32_t, self, 0x50) = newy;

        uint32_t v;
        FIELD(uint32_t, self, 0xb0) = CALL_THIS(0x417f40, GAME_VAR(uint32_t, 0x5f33ec), 1);
        v = Cfg_4194d0(0xc);
        FIELD(uint32_t, self, 0xb4) = v;
        if (v == 0) v = 10;
        FIELD(uint32_t, self, 0xb4) = v;

        int32_t h20 = (int32_t)CALL_THIS(0x480200, sb);
        int32_t h = (int32_t)CALL_THIS(0x4801e0, sb);
        uint32_t sel = (uint32_t)((((uint8_t)~GAME_VAR(uint8_t, 0xa54e5c)) ^ FIELD(uint8_t, self, 0x24)) & 1);
        int32_t iVar6 = (int32_t)(((sel ? 0x5cu : 0u) - 0x2eu) + FIELD(uint32_t, self, 0x34)) - h / 2;

        v = CALL_CDECL(0x402800, (uint32_t)FIELD(uint16_t, self, 0x10)) & 0xffff;
        if (newy > (int32_t)v) {
            FIELD(uint32_t, self, 0xb0) = CALL_THIS(0x417f40, GAME_VAR(uint32_t, 0x5f33ec), 2);
            v = Cfg_4194d0(0x14);
        } else {
            uint32_t v2 = CALL_CDECL(0x402800, (uint32_t)FIELD(uint16_t, self, 0x10)) & 0xffff;
            if (newy < (int32_t)v2) {
                FIELD(uint32_t, self, 0xb0) = CALL_THIS(0x417f40, GAME_VAR(uint32_t, 0x5f33ec), 3);
                v = Cfg_4194d0(0x1c);
            } else {
                FIELD(uint32_t, self, 0xb0) = CALL_THIS(0x417f40, GAME_VAR(uint32_t, 0x5f33ec), 1);
                v = Cfg_4194d0(0xc);
            }
        }
        FIELD(uint32_t, self, 0xb4) = v;
        if (v == 0) v = 10;
        FIELD(uint32_t, self, 0xb4) = v;

        int32_t l18 = h20 / 2;
        int32_t l14 = (h20 * 5) / 2;
        int32_t iVar9 = FIELD(int32_t, self, 0x30) + l18 + l14;
        uint32_t iVar7 = ((FIELD(uint16_t, self, 0x24) & 0x4000) ? 0x60u : 0u) + 0xa0u;
        int32_t w = (int32_t)CALL_THIS(0x480230, sb, (uint32_t)newy, 0, 0);
        CALL_THIS(0x480500, sb, param_, (uint32_t)(w / 2 + iVar9), (uint32_t)iVar6,
                  (uint32_t)newy, iVar7, 0, 0);

        if (dy > 0) {
            uint8_t *g2 = (uint8_t *)GAME_VAR(uint32_t, 0x5f2fd8);
            uint32_t idx = Slot_Acquire_4194d0(g2, ((GAME_VAR(uint32_t, 0x5f2fb4) >> 2) & 1) + 10);
            uint32_t yy = (uint32_t)iVar6 - ((GAME_VAR(uint32_t, 0x5f2fb4) >> 1) & 3) - 7;
            DrawSlot_4194d0(param, Slot_Tex_4194d0(g2, idx), (uint32_t)iVar9, yy);
        } else if (dy < 0) {
            uint8_t *g2 = (uint8_t *)GAME_VAR(uint32_t, 0x5f2fd8);
            uint32_t idx = Slot_Acquire_4194d0(g2, ((GAME_VAR(uint32_t, 0x5f2fb4) >> 2) & 1) + 12);
            uint32_t yy = ((GAME_VAR(uint32_t, 0x5f2fb4) >> 1) & 3) + (uint32_t)iVar6 - 9;
            DrawSlot_4194d0(param, Slot_Tex_4194d0(g2, idx), (uint32_t)iVar9, yy);
        }

        FIELD(uint32_t, self, 0xb0) = CALL_THIS(0x417f40, GAME_VAR(uint32_t, 0x5f33ec), 1);
        v = Cfg_4194d0(0xc);
        FIELD(uint32_t, self, 0xb4) = v;
        if (v == 0) v = 10;
        FIELD(uint32_t, self, 0xb4) = v;
        CALL_THIS(0x480300, sb, param_, (uint32_t)(FIELD(int32_t, self, 0x30) + l18),
                  (uint32_t)iVar6, 10, 0xa0, 0);

        v = CALL_CDECL(0x4027b0, (uint32_t)FIELD(uint16_t, self, 0x10)) & 0xffff;
        if (newx > (int32_t)v) {
            uint8_t *g = (uint8_t *)GAME_VAR(uint32_t, 0x5f33ec);
            uint32_t idx = Slot_Acquire_4194d0(g, 2);
            FIELD(uint32_t, self, 0xb0) = Slot_Tex_4194d0(g, idx);
            v = Cfg_4194d0(0x14);
        } else {
            uint32_t v2 = CALL_CDECL(0x4027b0, (uint32_t)FIELD(uint16_t, self, 0x10)) & 0xffff;
            uint8_t *g = (uint8_t *)GAME_VAR(uint32_t, 0x5f33ec);
            if (newx < (int32_t)v2) {
                uint32_t idx = Slot_Acquire_4194d0(g, 3);
                FIELD(uint32_t, self, 0xb0) = Slot_Tex_4194d0(g, idx);
                v = Cfg_4194d0(0x1c);
            } else {
                uint32_t idx = Slot_Acquire_4194d0(g, 1);
                FIELD(uint32_t, self, 0xb0) = Slot_Tex_4194d0(g, idx);
                v = Cfg_4194d0(0xc);
            }
        }
        FIELD(uint32_t, self, 0xb4) = v;
        if (v == 0) v = 10;
        FIELD(uint32_t, self, 0xb4) = v;

        int32_t iVar10 = FIELD(int32_t, self, 0x30) - h20 / 2 - l14;
        uint32_t iVar9b = ((FIELD(uint16_t, self, 0x24) & 0x4000) ? 0xffffffa0u : 0u) + 0x100u;
        w = (int32_t)CALL_THIS(0x480230, sb, (uint32_t)newx, 0, 0);
        CALL_THIS(0x480500, sb, param_, (uint32_t)(w / 2 + iVar10), (uint32_t)iVar6,
                  (uint32_t)newx, iVar9b, 0, 0);

        if (dx > 0) {
            uint8_t *g2 = (uint8_t *)GAME_VAR(uint32_t, 0x5f2fd8);
            uint32_t idx = Slot_Acquire_4194d0(g2, ((GAME_VAR(uint32_t, 0x5f2fb4) >> 2) & 1) + 10);
            uint32_t yy = (uint32_t)iVar6 - ((GAME_VAR(uint32_t, 0x5f2fb4) >> 1) & 3) - 7;
            DrawSlot_4194d0(param, Slot_Tex_4194d0(g2, idx), (uint32_t)iVar10, yy);
        } else if (dx < 0) {
            uint8_t *g2 = (uint8_t *)GAME_VAR(uint32_t, 0x5f2fd8);
            uint32_t idx = Slot_Acquire_4194d0(g2, ((GAME_VAR(uint32_t, 0x5f2fb4) >> 2) & 1) + 12);
            uint32_t yy = ((GAME_VAR(uint32_t, 0x5f2fb4) >> 1) & 3) + (uint32_t)iVar6 - 9;
            DrawSlot_4194d0(param, Slot_Tex_4194d0(g2, idx), (uint32_t)iVar10, yy);
        }
    }
done:
    {
        uint32_t f = FIELD(uint16_t, self, 0x24);
        if ((f & 0x8000) && ((f & 0x3e) <= 0x14)) {
            CALL_THIS(0x419b70, self, param_);
            CALL_THIS(0x41a3b0, self, param_);
            CALL_THIS(0x41a070, self, param_);
        }
    }
}
