#include "../decomp.h"

/* places a sprite/object for slot v: computes index, resets slot, then calls a1->vtbl[2] with centered coords */
GAME_FN(0x46b3f0, THISCALL, void, sub_46b3f0, (uint32_t self, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5)) {
    int32_t eax = 2;
    int32_t edx = (int32_t)a4;
    int32_t v;
    uint32_t obj;
    uint32_t esi;

    if (GAME_VAR(uint32_t, 0x5f33a0) == self) {
        if ((a5 & 0xff) != 0) {
            obj = GAME_VAR(uint32_t, 0x5f3390);
            FIELD(int32_t, obj, 0x110) = FIELD(int32_t, obj, 0x110) + 0x19;
            edx += 4;
        }
        obj = GAME_VAR(uint32_t, 0x5f3390);
        int32_t c = (int32_t)((uint32_t)FIELD(int32_t, obj, 0x110) & 0x800000ffu);
        if (c < 0) {
            c = (int32_t)((((uint32_t)c - 1u) | 0xffffff00u) + 1u);
        }
        uint32_t idx = ((uint32_t)c - 0x80u) & 0x1ffu;
        int32_t t = (int32_t)((uint32_t)GAME_VAR(int32_t, 0xa52ee8 + idx * 4) << 2);
        if ((int32_t)((uint32_t)t & 0xffff0000u) < 0x30000) {
            eax = t >> 16;
        } else {
            eax = 3;
        }
        eax += edx;
    }
    obj = GAME_VAR(uint32_t, 0x5f3390);
    v = eax + 2;
    esi = obj + 0x114;
    {
        uint32_t o164 = FIELD(uint32_t, obj, 0x164);
        CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, o164, 0), 0), o164, &v);
    }
    CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, esi, 0), 8), esi, (uint32_t)v, 0xffffffffu);
    FIELD(uint32_t, FIELD(uint32_t, esi, 0x28), (uint32_t)v * 4u) = 0;
    {
        uint32_t spr = FIELD(uint32_t, FIELD(uint32_t, esi, 0x60), (uint32_t)v * 8u + 4u);
        CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, spr, 0), 0x64), spr, 0x14, 0x14);
        int32_t h = GAME_VAR(int32_t, 0x5f3008);
        int32_t w = GAME_VAR(int32_t, 0x5f3004);
        int32_t y = (int32_t)a3 - (h / 2) - 3;
        int32_t x = (int32_t)a2 - (w / 2) - 3;
        CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, a1, 0), 8), a1, spr, (uint32_t)x, (uint32_t)y, 0, 0, 0);
    }
}
