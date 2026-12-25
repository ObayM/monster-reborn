#include "../decomp.h"

static uint32_t r32_41c6d0(uint32_t a) { return *(volatile uint32_t *)(uintptr_t)a; }
static void w32_41c6d0(uint32_t a, uint32_t v) { *(volatile uint32_t *)(uintptr_t)a = v; }
static uint8_t r8_41c6d0(uint32_t a) { return *(volatile uint8_t *)(uintptr_t)a; }
static void w8_41c6d0(uint32_t a, uint8_t v) { *(volatile uint8_t *)(uintptr_t)a = v; }

/* updates a panel's scroll position and transfers two selected entries, blitting one surface onto another */
GAME_FN(0x41c6d0, THISCALL, uint32_t, sub_41c6d0, (uint8_t *self)) {
    uint32_t s = (uint32_t)(uintptr_t)self;
    uint8_t *frame = (uint8_t *)guest_frame();
    uint32_t slot8 = (uint32_t)(uintptr_t)(frame + 0x8);
    uint32_t slotc = (uint32_t)(uintptr_t)(frame + 0xc);

    uint32_t p = r32_41c6d0(s + 0x1dc);
    uint32_t vt = r32_41c6d0(p);
    CALL_THIS(r32_41c6d0(vt + 0x34), p);

    uint32_t obj = GAME_VAR(uint32_t, 0x5f33e0);
    vt = r32_41c6d0(obj);
    CALL_THIS(r32_41c6d0(vt + 4), obj,
              (uint32_t)(uintptr_t)(frame + 0x14),
              (uint32_t)(uintptr_t)(frame + 0x10));

    uint32_t esi = s + 0x1e0;
    uint32_t r = CALL(sub_417f40, esi, 0);

    vt = r32_41c6d0(r);
    CALL_THIS(r32_41c6d0(vt + 0x38), r,
              (uint32_t)(uintptr_t)(frame + 0x1c),
              (uint32_t)(uintptr_t)(frame + 0x18));

    obj = GAME_VAR(uint32_t, 0x5f33e0);
    vt = r32_41c6d0(obj);
    int32_t dir = (int32_t)CALL_THIS(r32_41c6d0(vt + 0x44), obj);

    if (dir > 0) {
        p = r32_41c6d0(s + 0x1dc);
        if (r8_41c6d0(p + 0x3c) != 0) {
            uint32_t v = r32_41c6d0(p + 0x54) - r32_41c6d0(p + 0x60);
            uint32_t lim = r32_41c6d0(p + 0x58);
            w32_41c6d0(p + 0x54, ((int32_t)v > (int32_t)lim) ? v : lim);
        }
    } else if (dir < 0) {
        p = r32_41c6d0(s + 0x1dc);
        if (r8_41c6d0(p + 0x3c) != 0) {
            uint32_t v = r32_41c6d0(p + 0x54) + r32_41c6d0(p + 0x60);
            uint32_t lim = r32_41c6d0(p + 0x5c);
            w32_41c6d0(p + 0x54, ((int32_t)v < (int32_t)lim) ? v : lim);
        }
    }

    uint32_t t = CALL(Keys_IsPressed, GAME_VAR(uint32_t, Keys_Object), 0x17);
    if ((uint8_t)t != 0) {
        p = r32_41c6d0(s + 0x1dc);
        if (r8_41c6d0(p + 0x3c) != 0) {
            uint32_t v = r32_41c6d0(p + 0x54) - r32_41c6d0(p + 0x60);
            uint32_t lim = r32_41c6d0(p + 0x58);
            w32_41c6d0(p + 0x54, ((int32_t)v > (int32_t)lim) ? v : lim);
        }
    } else {
        t = CALL(Keys_IsPressed, GAME_VAR(uint32_t, Keys_Object), 0x18);
        if ((uint8_t)t != 0) {
            p = r32_41c6d0(s + 0x1dc);
            if (r8_41c6d0(p + 0x3c) != 0) {
                uint32_t v = r32_41c6d0(p + 0x54) + r32_41c6d0(p + 0x60);
                uint32_t lim = r32_41c6d0(p + 0x5c);
                w32_41c6d0(p + 0x54, ((int32_t)v < (int32_t)lim) ? v : lim);
            }
        }
    }

    uint32_t v14 = r32_41c6d0(s + 0x14);
    uint32_t v10 = r32_41c6d0(s + 0x10);
    if (v14 == v10) {
        return v14;
    }

    uint32_t objA = r32_41c6d0(s + 0x230);
    w32_41c6d0(slot8, 0);
    uint32_t vtA = r32_41c6d0(objA);
    CALL_THIS(r32_41c6d0(vtA), objA, slot8);

    uint32_t idx = r32_41c6d0(slot8);
    uint32_t vtB = r32_41c6d0(esi);
    CALL_THIS(r32_41c6d0(vtB + 8), esi, idx, 0xffffffffu);

    uint32_t base1 = r32_41c6d0(s + 0x208);
    idx = r32_41c6d0(slot8);
    w32_41c6d0(base1 + idx * 4, 0);
    uint32_t base2 = r32_41c6d0(s + 0x240);
    idx = r32_41c6d0(slot8);
    uint32_t ptr = r32_41c6d0(base2 + idx * 8 + 4);
    w8_41c6d0(ptr + 0x7a, 1);

    uint32_t g2 = GAME_VAR(uint32_t, 0x5f2ff8);
    uint32_t sel = r32_41c6d0(s + 0x10);
    uint32_t objC = r32_41c6d0(g2 + 0x50);
    w32_41c6d0(slot8, sel);
    uint32_t vtC = r32_41c6d0(objC);
    CALL_THIS(r32_41c6d0(vtC), objC, slot8);

    idx = r32_41c6d0(slot8);
    uint32_t vtG2 = r32_41c6d0(g2);
    CALL_THIS(r32_41c6d0(vtG2 + 8), g2, idx, 0xffffffffu);

    uint32_t gbase1 = r32_41c6d0(g2 + 0x28);
    idx = r32_41c6d0(slot8);
    w32_41c6d0(slotc, 0);
    w32_41c6d0(gbase1 + idx * 4, 0);
    uint32_t gbase2 = r32_41c6d0(g2 + 0x60);
    idx = r32_41c6d0(slot8);
    uint32_t src = r32_41c6d0(gbase2 + idx * 8 + 4);

    uint32_t objA2 = r32_41c6d0(s + 0x230);
    uint32_t vtA2 = r32_41c6d0(objA2);
    CALL_THIS(r32_41c6d0(vtA2), objA2, slotc);

    idx = r32_41c6d0(slotc);
    vtB = r32_41c6d0(esi);
    CALL_THIS(r32_41c6d0(vtB + 8), esi, idx, 0xffffffffu);

    base1 = r32_41c6d0(s + 0x208);
    idx = r32_41c6d0(slotc);
    w32_41c6d0(base1 + idx * 4, 0);
    base2 = r32_41c6d0(s + 0x240);
    idx = r32_41c6d0(slotc);
    uint32_t dst = r32_41c6d0(base2 + idx * 8 + 4);

    return CALL(Surface_BlitConvert, dst, src, 2, 0x4a, 0, 0, 0);
}
