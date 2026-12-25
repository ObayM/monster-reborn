#include "../decomp.h"

/* spawns/updates a two-image sprite effect: lazily initialises a shared object, picks frames and draws scaled quads */
static uint32_t sub_451980_rd32(uint32_t a) { return *(uint32_t *)(uintptr_t)a; }
static void sub_451980_wr32(uint32_t a, uint32_t v) { *(uint32_t *)(uintptr_t)a = v; }
static void sub_451980_wr8(uint32_t a, uint8_t v) { *(uint8_t *)(uintptr_t)a = v; }

/* signed division by 256 as emitted by MSVC (cdq; and edx,0xff; add; sar 8) */
static int32_t sub_451980_div256(int32_t x)
{
    return (int32_t)((uint32_t)x + ((uint32_t)(x >> 31) & 0xffu)) >> 8;
}
/* signed division by 2 as emitted by MSVC (cdq; sub; sar 1) */
static int32_t sub_451980_div2(int32_t x)
{
    return (int32_t)((uint32_t)x - (uint32_t)(x >> 31)) >> 1;
}

GAME_FN(0x451980, THISCALL, void, DuelStartEffect_Draw, (uint32_t self, uint32_t arg))
{
    uint8_t *gf = (uint8_t *)guest_frame();
    uint32_t P = (uint32_t)Game_Instance;
    uint32_t base = P + 0x38c;

    uint32_t init0 = sub_451980_rd32(base + 0x28);
    sub_451980_wr32((uint32_t)(uintptr_t)(gf + 0x18), self);

    if (init0 == 0) {
        uint32_t v = CALL(Surface_MakeNew);
        uint32_t vt = sub_451980_rd32(base + 0x24);
        CALL_THIS(sub_451980_rd32(vt + 4), base + 0x24);
        if (v != 0) {
            sub_451980_wr32(base + 0x28, v);
            sub_451980_wr32(base + 0x30, base + 0x24);
            sub_451980_wr32(base + 0x2c, base + 0x24);
        }
        uint32_t o = sub_451980_rd32(base + 0x28);
        CALL_THIS(sub_451980_rd32(sub_451980_rd32(o) + 0x68), o, 0x320, 0x258, 0);
        o = sub_451980_rd32(base + 0x28);
        sub_451980_wr8(o + 0x7a, 1);
    }

    {
        uint32_t obj = sub_451980_rd32(base + 0x28);
        CALL_THIS(sub_451980_rd32(sub_451980_rd32(arg) + 0x0c), arg,
                  obj, 0, 0, 0, 0, 0);
    }

    int32_t lvl = (int32_t)sub_451980_rd32(self + 0x10);
    int32_t scale;
    int32_t scale2;

    if (lvl < 0x40) {
        uint32_t idx = ((uint32_t)lvl * 2u) & 0x1ffu;
        int32_t t = (int32_t)sub_451980_rd32(ADDR(Math_Cosines) + idx * 4u);
        int32_t q = sub_451980_div256(t);
        q = sub_451980_div2(q);
        scale = (int32_t)((uint32_t)q + 0x100u);
    } else {
        scale = 0x100;
    }

    if (lvl < 0x40) {
        uint32_t idx = ((uint32_t)lvl * 2u - 0x80u) & 0x1ffu;
        scale2 = (int32_t)sub_451980_rd32(ADDR(Math_Cosines) + idx * 4u) >> 8;
    } else if (lvl <= 0x100) {
        scale2 = 0x100;
    } else {
        uint32_t idx = ((uint32_t)lvl * 2u) & 0x1ffu;
        scale2 = (int32_t)sub_451980_rd32(ADDR(Math_Cosines) + idx * 4u) >> 8;
    }

    uint32_t sub = self + 0x14;
    uint32_t *pslot = (uint32_t *)(gf + 0x28);

    {
        uint32_t f64 = sub_451980_rd32(self + 0x64);
        *pslot = 0;
        CALL_THIS(sub_451980_rd32(sub_451980_rd32(f64)), f64, pslot);
    }

    uint32_t idx1 = *pslot;
    CALL_THIS(sub_451980_rd32(sub_451980_rd32(sub) + 8), sub, idx1, 0xffffffffu);
    sub_451980_wr32(sub_451980_rd32(sub + 0x28) + idx1 * 4, 0);

    uint32_t arr = sub_451980_rd32(sub + 0x60);
    uint32_t item = sub_451980_rd32(arr + idx1 * 8 + 4);
    uint32_t *pA = (uint32_t *)(gf + 0x10);
    uint32_t *pB = (uint32_t *)(gf + 0x14);
    CALL_THIS(sub_451980_rd32(sub_451980_rd32(item) + 0x38), item, pA, pB);

    uint32_t f64b = sub_451980_rd32(self + 0x64);
    int32_t p1 = (int32_t)((uint32_t)(*pA) * (uint32_t)scale);
    int32_t s1 = sub_451980_div256(p1);
    *pslot = 0;
    *(int32_t *)(gf + 0x1c) = s1;
    int32_t p2 = (int32_t)((uint32_t)(*pB) * (uint32_t)scale);
    int32_t s2 = sub_451980_div256(p2);
    *(int32_t *)(gf + 0x20) = s2;

    CALL_THIS(sub_451980_rd32(sub_451980_rd32(f64b)), f64b, pslot);
    idx1 = *pslot;
    CALL_THIS(sub_451980_rd32(sub_451980_rd32(sub) + 8), sub, idx1, 0xffffffffu);
    sub_451980_wr32(sub_451980_rd32(sub + 0x28) + idx1 * 4, 0);

    int32_t s1v = *(int32_t *)(gf + 0x1c);
    int32_t s2v = *(int32_t *)(gf + 0x20);
    uint32_t a2 = (uint32_t)0x190 - (uint32_t)sub_451980_div2(s1v);
    uint32_t a3 = (uint32_t)0x12c - (uint32_t)sub_451980_div2(s2v);

    uint32_t idx2 = *pslot;
    uint32_t arr2 = sub_451980_rd32(sub + 0x60);
    uint32_t item2 = sub_451980_rd32(arr2 + idx2 * 8 + 4);

    CALL_THIS(sub_451980_rd32(sub_451980_rd32(arg) + 0x48), arg,
              item2, a2, a3, (uint32_t)scale2, 0,
              (uint32_t)(uintptr_t)(gf + 0x1c), 0);

    uint32_t saved = sub_451980_rd32((uint32_t)(uintptr_t)(gf + 0x18));
    int32_t fin = (int32_t)sub_451980_rd32(saved + 0x10);
    if (fin >= 0x140) {
        sub_451980_wr8(saved + 0x04, 0);
        uint32_t g = DuelTransition_Instance;
        if (g != 0) {
            sub_451980_wr8(g + 0x05, 0);
        }
    }
}
