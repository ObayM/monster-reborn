#include "../decomp.h"

/* sends two status records to a sink and updates per-state tables through virtual calls */
GAME_FN(0x47ebf0, THISCALL, void, CardAlbum_DrawPageArrows, (uint8_t *self, uint32_t arg)) {
    if (FIELD(uint8_t, self, 0x43d) == 0)
        return;

    uint8_t *frame = (uint8_t *)guest_frame();
    uint32_t *argslot = (uint32_t *)(frame + 0x10);
    uint32_t sink = arg;

    uint32_t a;
    if (FIELD(uint8_t, self, 0x43c) == 0)
        a = 2;
    else
        a = (uint32_t)(FIELD(int32_t, self, 0x42c) == -3);

    uint8_t *base = (uint8_t *)FIELD(uint32_t, self, 0x384);
    int32_t val = FIELD(int32_t, base, a * 8 + 0x6c);

    uint32_t *loc = (uint32_t *)(frame + 0x4);
    loc[0] = a + 0xd;
    loc[1] = (uint32_t)val;

    uint8_t *obj = (uint8_t *)FIELD(uint32_t, self, 0x3cc);
    uint32_t vtObj = FIELD(uint32_t, obj, 0);
    CALL_THIS(FIELD(uint32_t, (uint8_t *)vtObj, 0), obj, loc);

    uint32_t idx = loc[0];
    uint8_t *sub = self + 0x37c;
    uint32_t vtSub = FIELD(uint32_t, sub, 0);
    CALL_THIS(FIELD(uint32_t, (uint8_t *)vtSub, 8), sub, idx, 0xffffffffu);

    uint32_t idxZero = loc[0];
    uint8_t *zeroBase = (uint8_t *)FIELD(uint32_t, sub, 0x28);
    FIELD(uint32_t, zeroBase, idxZero * 4) = 0;

    int32_t rem = val % 1000;
    uint32_t vtSink = FIELD(uint32_t, (uint8_t *)sink, 0);
    *argslot = vtSink;
    int32_t quot = val / 1000;

    uint8_t *tbl = (uint8_t *)FIELD(uint32_t, sub, 0x60);
    uint32_t idxX = loc[0];
    uint32_t x1 = FIELD(uint32_t, tbl, idxX * 8 + 4);
    CALL_THIS(FIELD(uint32_t, (uint8_t *)*argslot, 0xc), (uint8_t *)sink,
              x1, (uint32_t)quot, (uint32_t)rem, 0u, 0u, 0u);

    uint32_t a2;
    if (FIELD(uint8_t, self, 0x43c) != 0)
        a2 = 2;
    else
        a2 = (uint32_t)(FIELD(int32_t, self, 0x42c) == -2);

    uint32_t loc2 = a2 + 0x10;
    uint8_t *base2 = (uint8_t *)FIELD(uint32_t, self, 0x384);
    *argslot = loc2;
    int32_t val2 = FIELD(int32_t, base2, loc2 * 8 + 4);

    uint8_t *obj2 = (uint8_t *)FIELD(uint32_t, sub, 0x50);
    uint32_t vtObj2 = FIELD(uint32_t, obj2, 0);
    CALL_THIS(FIELD(uint32_t, (uint8_t *)vtObj2, 0), obj2, argslot);

    uint32_t idx2 = *argslot;
    uint32_t vtSub2 = FIELD(uint32_t, sub, 0);
    CALL_THIS(FIELD(uint32_t, (uint8_t *)vtSub2, 8), sub, idx2, 0xffffffffu);

    uint32_t idx2z = *argslot;
    uint8_t *zeroBase2 = (uint8_t *)FIELD(uint32_t, sub, 0x28);
    FIELD(uint32_t, zeroBase2, idx2z * 4) = 0;

    int32_t rem2 = val2 % 1000;
    uint8_t *tbl2 = (uint8_t *)FIELD(uint32_t, sub, 0x60);
    uint32_t vtSink2 = FIELD(uint32_t, (uint8_t *)sink, 0);
    int32_t quot2 = val2 / 1000;

    uint32_t idx2x = *argslot;
    uint32_t x2 = FIELD(uint32_t, tbl2, idx2x * 8 + 4);
    CALL_THIS(FIELD(uint32_t, (uint8_t *)vtSink2, 0xc), (uint8_t *)sink,
              x2, (uint32_t)quot2, (uint32_t)rem2, 0u, 0u, 0u);
}
