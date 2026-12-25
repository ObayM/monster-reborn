#include "../decomp.h"

static int32_t Sar32(uint32_t v, int n) {
    if (n == 0) return (int32_t)v;
    uint32_t r = v >> n;
    if (v & 0x80000000u) r |= ~0u << (32 - n);
    return (int32_t)r;
}

/* Renders the unit/base and its eight attached parts. */
GAME_FN(0x44f390, THISCALL, void, SetEffect_Draw, (uint8_t *self, uint8_t *arg)) {
    int32_t L18 = 0;
    int32_t L1c = 0;
    uint32_t L10;
    uint32_t L14ptr;
    uint32_t L20;
    uint32_t L24;

    int32_t n1 = (int32_t)FIELD(uint32_t, self, 0x10);
    uint32_t idx1 = ((uint32_t)(n1 / 2)) & 0x1ffu;
    uint32_t t1 = FIELD(uint32_t, (void *)ADDR(Math_Cosines), idx1 * 4u);
    L24 = (uint32_t)Sar32(0u - t1, 8);

    if (n1 < 0x80) {
        L20 = 0x10000u;
    } else {
        L20 = (uint32_t)n1 << 9;
    }

    uint32_t idx2 = ((uint32_t)n1 - 0x80u) & 0x1ffu;
    uint32_t t2 = FIELD(uint32_t, (void *)ADDR(Math_Cosines), idx2 * 4u);
    int32_t ebp = Sar32(t2 * 0xb0u, 16);

    uint32_t gbit = (~(uint32_t)Duel_Seats) & 1u;
    uint32_t w = FIELD(uint16_t, self, 0x1c);
    uint32_t wc = (~w) & 1u;
    uint32_t bit14 = (w >> 14) & 1u;
    uint32_t sel = (bit14 + 2u * (gbit ^ wc)) * 0x5au;

    uint32_t gameobj = CALL(CardArt_GetFieldPicture, self + 0xac, sel);

    uint32_t gvt = FIELD(uint32_t, (void *)(uint32_t)gameobj, 0);
    uint32_t gfn38 = FIELD(uint32_t, (void *)(uint32_t)gvt, 0x38);
    CALL_THIS(gfn38, (void *)(uint32_t)gameobj, &L1c, &L18);

    uint32_t n2 = FIELD(uint32_t, self, 0x10);
    uint32_t idx2b = (n2 - 0x80u) & 0x1ffu;
    uint32_t t2b = FIELD(uint32_t, (void *)ADDR(Math_Cosines), idx2b * 4u);
    int32_t l40 = Sar32(t2b, 9);

    uint32_t arg2 = FIELD(uint32_t, self, 0x14) - (uint32_t)(L1c / 2);
    uint32_t arg3 = FIELD(uint32_t, self, 0x18) - (uint32_t)(L18 / 2);

    uint32_t argvt = FIELD(uint32_t, arg, 0);
    uint32_t argfn_ac = FIELD(uint32_t, (void *)(uint32_t)argvt, 0xac);
    CALL_THIS(argfn_ac, arg, (void *)(uint32_t)gameobj, arg2, arg3,
              (uint32_t)l40, 0u, 0u, 0u);

    L10 = (FIELD(uint8_t, self, 0x1e) == 0) ? 1u : 0u;

    uint32_t obj70 = FIELD(uint32_t, self, 0x70);
    uint32_t vt70 = FIELD(uint32_t, (void *)(uint32_t)obj70, 0);
    uint32_t fn70 = FIELD(uint32_t, (void *)(uint32_t)vt70, 0);
    CALL_THIS(fn70, (void *)(uint32_t)obj70, &L10);

    uint32_t basevt = FIELD(uint32_t, self, 0x20);
    uint32_t basefn8 = FIELD(uint32_t, (void *)(uint32_t)basevt, 8);
    CALL_THIS(basefn8, self + 0x20, L10, 0xffffffffu);

    uint32_t arr = FIELD(uint32_t, self, 0x48);
    FIELD(uint32_t, (void *)(uint32_t)arr, L10 * 4u) = 0u;

    uint32_t slot = FIELD(uint32_t, self, 0x80);
    uint32_t slotptr = FIELD(uint32_t, (void *)(uint32_t)slot, L10 * 8u + 4u);
    uint32_t f14 = FIELD(uint32_t, self, 0x14);
    uint32_t f18 = FIELD(uint32_t, self, 0x18);
    CALL(Sprite_DrawBlendedRotated, arg, (void *)(uint32_t)slotptr, f14, f18,
               L24, L20, L20, (uint32_t)ebp);

    L10 = 2u;

    obj70 = FIELD(uint32_t, self, 0x70);
    vt70 = FIELD(uint32_t, (void *)(uint32_t)obj70, 0);
    fn70 = FIELD(uint32_t, (void *)(uint32_t)vt70, 0);
    CALL_THIS(fn70, (void *)(uint32_t)obj70, &L10);

    basevt = FIELD(uint32_t, self, 0x20);
    basefn8 = FIELD(uint32_t, (void *)(uint32_t)basevt, 8);
    CALL_THIS(basefn8, self + 0x20, L10, 0xffffffffu);

    arr = FIELD(uint32_t, self, 0x48);
    FIELD(uint32_t, (void *)(uint32_t)arr, L10 * 4u) = 0u;

    slot = FIELD(uint32_t, self, 0x80);
    slotptr = FIELD(uint32_t, (void *)(uint32_t)slot, L10 * 8u + 4u);
    uint32_t svt = FIELD(uint32_t, (void *)(uint32_t)slotptr, 0);
    uint32_t sfn38 = FIELD(uint32_t, (void *)(uint32_t)svt, 0x38);
    CALL_THIS(sfn38, (void *)(uint32_t)slotptr, &L1c, &L18);

    uint8_t *partptr = self + 0x104;
    for (L20 = 0u; (int32_t)L20 < 0x80; L20 += 0x10u, partptr += 8) {
        uint32_t nloop = FIELD(uint32_t, self, 0x10);
        int32_t diff = (int32_t)(nloop - L20);
        int32_t q = diff / 8;

        if (diff >= 0) {
            uint8_t b1e = FIELD(uint8_t, self, 0x1e);
            L10 = ((uint32_t)q & 1u) + 2u * (b1e == 0 ? 1u : 0u) + 2u;

            obj70 = FIELD(uint32_t, self, 0x70);
            vt70 = FIELD(uint32_t, (void *)(uint32_t)obj70, 0);
            fn70 = FIELD(uint32_t, (void *)(uint32_t)vt70, 0);
            CALL_THIS(fn70, (void *)(uint32_t)obj70, &L10);

            basevt = FIELD(uint32_t, self, 0x20);
            basefn8 = FIELD(uint32_t, (void *)(uint32_t)basevt, 8);
            CALL_THIS(basefn8, self + 0x20, L10, 0xffffffffu);

            arr = FIELD(uint32_t, self, 0x48);
            FIELD(uint32_t, (void *)(uint32_t)arr, L10 * 4u) = 0u;

            slot = FIELD(uint32_t, self, 0x80);
            slotptr = FIELD(uint32_t, (void *)(uint32_t)slot, L10 * 8u + 4u);

            argvt = FIELD(uint32_t, arg, 0);
            L24 = argvt;

            uint32_t prod_u = (uint32_t)q * (uint32_t)q;
            int32_t prod_s = (int32_t)prod_u;
            uint32_t term = (uint32_t)(prod_s / 16);

            uint32_t y = FIELD(uint32_t, partptr, 4)
                       - term
                       - (uint32_t)(L18 / 2);
            uint32_t x = FIELD(uint32_t, partptr, 0)
                       - (uint32_t)(L1c / 2);

            uint32_t argfn_b0 = FIELD(uint32_t, (void *)(uint32_t)L24, 0xb0);
            CALL_THIS(argfn_b0, arg, (void *)(uint32_t)slotptr, x, y,
                      (uint32_t)ebp, 0u, 0u, 0u);
        }
    }
}
