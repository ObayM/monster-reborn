#include "../decomp.h"

static int32_t Asr32_450fd0(int32_t v, unsigned n) {
    uint32_t u, r;
    if (n == 0) return v;
    u = (uint32_t)v;
    r = u >> n;
    if (v < 0) r |= ~0u << (32u - n);
    return (int32_t)r;
}

static int32_t Mul32_450fd0(int32_t a, int32_t b) {
    return (int32_t)((uint32_t)a * (uint32_t)b);
}

/* draws the radial ring and blends the selected sprite through the draw routine */
GAME_FN(0x450fd0, THISCALL, uint32_t, BreakEffect_Draw, (uint8_t *self, uint8_t *arg)) {
    uint8_t *frame = (uint8_t *)guest_frame();
    FIELD(uint32_t, frame, 0x10) = 0;

    uint32_t obj70 = FIELD(uint32_t, self, 0x70);
    uint32_t vt70 = FIELD(uint32_t, (uint8_t *)obj70, 0);
    uint32_t fn70 = FIELD(uint32_t, (uint8_t *)vt70, 0);
    CALL_THIS(fn70, (uint8_t *)obj70, frame + 0x10);

    uint32_t index = FIELD(uint32_t, frame, 0x10);
    uint32_t vt20 = FIELD(uint32_t, self + 0x20, 0);
    uint32_t fn20 = FIELD(uint32_t, (uint8_t *)vt20, 8);
    CALL_THIS(fn20, self + 0x20, index, 0xffffffffu);

    index = FIELD(uint32_t, frame, 0x10);
    uint32_t arr48 = FIELD(uint32_t, self, 0x48);
    FIELD(uint32_t, (uint8_t *)arr48, index * 4u) = 0;

    uint32_t ptr80 = FIELD(uint32_t, self, 0x80);
    uint32_t objSel = FIELD(uint32_t, (uint8_t *)ptr80, index * 8u + 4u);

    uint32_t vtSel0 = FIELD(uint32_t, (uint8_t *)objSel, 0);
    uint32_t fnSel0 = FIELD(uint32_t, (uint8_t *)vtSel0, 0x38);
    FIELD(uint32_t, frame, 0x1c) = objSel;
    CALL_THIS(fnSel0, (uint8_t *)objSel, frame + 0x18, frame + 0x14);

    int32_t angle = (int32_t)FIELD(uint32_t, self, 0x10);
    int32_t scale = angle / 8;
    FIELD(uint32_t, frame, 0x10) = (uint32_t)scale;

    for (int32_t i = 0; i < 0xa00; i += 0x200) {
        uint32_t vtArg = FIELD(uint32_t, arg, 0);
        FIELD(uint32_t, frame, 0x20) = vtArg;

        uint32_t u = (uint32_t)(i / 5);
        uint8_t angleLo = FIELD(uint8_t, self, 0x10);
        uint32_t low = (uint32_t)(uint8_t)(0xffu - (uint32_t)angleLo);
        uint32_t packed = (u & 0xffffff00u) | low;

        uint32_t idx1 = (u - 0x80u) & 0x1ffu;
        uint32_t idx2 = u & 0x1ffu;
        const int32_t *tbl = (const int32_t *)ADDR(Math_Cosines);
        int32_t t1 = tbl[idx1];
        int32_t t2 = tbl[idx2];

        int32_t curScale = (int32_t)FIELD(uint32_t, frame, 0x10);
        int32_t term1 = Asr32_450fd0(Mul32_450fd0(t1, curScale), 16);
        int32_t term2 = Asr32_450fd0(Mul32_450fd0(t2, curScale), 16);

        int32_t half14 = (int32_t)FIELD(uint32_t, frame, 0x14) / 2;
        int32_t half18 = (int32_t)FIELD(uint32_t, frame, 0x18) / 2;

        uint32_t y = FIELD(uint32_t, self, 0x18) + (uint32_t)term1 - (uint32_t)half14;
        uint32_t x = FIELD(uint32_t, self, 0x14) + (uint32_t)term2 - (uint32_t)half18;

        uint32_t curObjSel = FIELD(uint32_t, frame, 0x1c);
        uint32_t vtLoaded = FIELD(uint32_t, frame, 0x20);
        uint32_t fnArg = FIELD(uint32_t, (uint8_t *)vtLoaded, 0xac);
        CALL_THIS(fnArg, arg, curObjSel, x, y, packed, 0u, 0u, 0u);
    }

    uint32_t flags = (uint32_t)FIELD(uint16_t, self, 0x1c);
    uint32_t g = (uint32_t)Duel_Seats;
    uint32_t bit = ((~g) & 1u) ^ ((~flags) & 1u);
    uint32_t id = ((flags >> 14) & 1u) + bit * 2u;
    uint32_t param = id * 0x5au;

    uint32_t selected;
    if ((flags & 0x3eu) == 0x16u) {
        selected = CALL(CardArt_GetHandPicture, self + 0xac, param);
    } else {
        selected = CALL(CardArt_GetFieldPicture, self + 0xac, param);
    }

    uint32_t vtSel = FIELD(uint32_t, (uint8_t *)selected, 0);
    uint32_t fnSel = FIELD(uint32_t, (uint8_t *)vtSel, 0x38);
    CALL_THIS(fnSel, (uint8_t *)selected, frame + 0x18, frame + 0x14);

    int32_t angle2 = (int32_t)FIELD(uint32_t, self, 0x10) / 2;
    uint32_t idxFinal = ((uint32_t)(angle2 - 0x80)) & 0x1ffu;
    uint32_t tv = (uint32_t)((const int32_t *)0xa52ee8)[idxFinal];
    uint32_t alpha = 0x100u - (uint32_t)Asr32_450fd0((int32_t)tv, 8);

    int32_t halfY = (int32_t)FIELD(uint32_t, frame, 0x14) / 2;
    int32_t halfX = (int32_t)FIELD(uint32_t, frame, 0x18) / 2;
    uint32_t cy = FIELD(uint32_t, self, 0x18) - (uint32_t)halfY;
    uint32_t cx = FIELD(uint32_t, self, 0x14) - (uint32_t)halfX;

    return CALL(Wipe_RippleWide, arg, selected, cx, cy, alpha, 0u, 0xffu, 0u);
}
