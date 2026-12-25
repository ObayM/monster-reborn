#include "../decomp.h"

typedef struct BlitRect BlitRect;
struct BlitRect {
    int32_t left;   /* 0x00 */
    int32_t top;    /* 0x04 */
    int32_t right;  /* 0x08 */
    int32_t bottom; /* 0x0c */
};
_Static_assert(offsetof(BlitRect, left) == 0x00 && offsetof(BlitRect, top) == 0x04 &&
               offsetof(BlitRect, right) == 0x08 && offsetof(BlitRect, bottom) == 0x0c, "BlitRect");

/* draws wrapped/normal tile strips through the surface blitter using recycled index slots */
GAME_FN(0x40e040, THISCALL, uint32_t, AffectMarks_DrawStrips, (uint8_t *self, uint32_t param)) {
    uint32_t out18, out1c, out20;
    int32_t out14;
    uint32_t tempIdx;
    uint32_t vtbl;
    uint32_t obj68;
    uint32_t arr40;
    uint32_t arr78;
    uint32_t item;
    uint32_t slot;
    uint32_t idx;
    int32_t field10;
    int32_t divisor;
    int32_t q;
    int32_t rem1;
    int32_t rem2;
    int32_t sum;
    int32_t diff;
    BlitRect rect24;
    BlitRect rect34;

    vtbl = FIELD(uint32_t, self, 0xa4);
    CALL_THIS(FIELD(uint32_t, (uint8_t *)vtbl, 0x38), self + 0xa4,
              (uint32_t)&out18, (uint32_t)&out1c);

    obj68 = FIELD(uint32_t, self, 0x68);
    tempIdx = 0;
    vtbl = FIELD(uint32_t, (uint8_t *)obj68, 0x00);
    CALL_THIS(FIELD(uint32_t, (uint8_t *)vtbl, 0x00), (uint8_t *)obj68,
              (uint32_t)&tempIdx);

    vtbl = FIELD(uint32_t, self, 0x18);
    CALL_THIS(FIELD(uint32_t, (uint8_t *)vtbl, 0x08), self + 0x18,
              tempIdx, 0xffffffff);

    arr40 = FIELD(uint32_t, self, 0x40);
    FIELD(uint32_t, (uint8_t *)arr40, tempIdx * 4) = 0;

    arr78 = FIELD(uint32_t, self, 0x78);
    item = FIELD(uint32_t, (uint8_t *)arr78, tempIdx * 8 + 4);
    vtbl = FIELD(uint32_t, (uint8_t *)item, 0x00);
    CALL_THIS(FIELD(uint32_t, (uint8_t *)vtbl, 0x38), (uint8_t *)item,
              (uint32_t)&out20, (uint32_t)&out14);

    field10 = FIELD(int32_t, self, 0x10);
    divisor = out14;
    rect24.left = 0;
    q = field10 / 8;
    rem1 = q % divisor;

    rect24.right = (int32_t)out18;
    rect24.top = rem1;

    sum = (int32_t)((uint32_t)q + out1c);
    rem2 = sum % divisor;
    rect24.bottom = rem2;

    if (rem2 < rem1) {
        obj68 = FIELD(uint32_t, self, 0x68);
        rect34.right = (int32_t)out18;
        rect34.left = 0;
        rect34.top = 0;
        rect34.bottom = rem2;

        tempIdx = 0;
        vtbl = FIELD(uint32_t, (uint8_t *)obj68, 0x00);
        CALL_THIS(FIELD(uint32_t, (uint8_t *)vtbl, 0x00), (uint8_t *)obj68,
                  (uint32_t)&tempIdx);

        vtbl = FIELD(uint32_t, self, 0x18);
        CALL_THIS(FIELD(uint32_t, (uint8_t *)vtbl, 0x08), self + 0x18,
                  tempIdx, 0xffffffff);

        arr40 = FIELD(uint32_t, self, 0x40);
        FIELD(uint32_t, (uint8_t *)arr40, tempIdx * 4) = 0;

        diff = (int32_t)((uint32_t)out14 - (uint32_t)rect24.top);
        arr78 = FIELD(uint32_t, self, 0x78);
        item = FIELD(uint32_t, (uint8_t *)arr78, tempIdx * 8 + 4);

        CALL(Surface_BlitConvert, self + 0xa4, item, 0, (uint32_t)diff,
                  (uint32_t)&rect34, 0, 0);

        rect24.bottom = out14;
    }

    obj68 = FIELD(uint32_t, self, 0x68);
    tempIdx = 0;
    vtbl = FIELD(uint32_t, (uint8_t *)obj68, 0x00);
    CALL_THIS(FIELD(uint32_t, (uint8_t *)vtbl, 0x00), (uint8_t *)obj68,
              (uint32_t)&tempIdx);

    vtbl = FIELD(uint32_t, self, 0x18);
    CALL_THIS(FIELD(uint32_t, (uint8_t *)vtbl, 0x08), self + 0x18,
              tempIdx, 0xffffffff);

    arr40 = FIELD(uint32_t, self, 0x40);
    FIELD(uint32_t, (uint8_t *)arr40, tempIdx * 4) = 0;

    arr78 = FIELD(uint32_t, self, 0x78);
    item = FIELD(uint32_t, (uint8_t *)arr78, tempIdx * 8 + 4);
    CALL(Surface_BlitConvert, self + 0xa4, item, 0, 0, (uint32_t)&rect24, 0, 0);

    slot = param;
    obj68 = FIELD(uint32_t, self, 0x68);
    vtbl = FIELD(uint32_t, (uint8_t *)obj68, 0x00);
    CALL_THIS(FIELD(uint32_t, (uint8_t *)vtbl, 0x00), (uint8_t *)obj68,
              (uint32_t)&slot);

    idx = slot;
    vtbl = FIELD(uint32_t, self, 0x18);
    CALL_THIS(FIELD(uint32_t, (uint8_t *)vtbl, 0x08), self + 0x18,
              idx, 0xffffffff);

    arr40 = FIELD(uint32_t, self, 0x40);
    FIELD(uint32_t, (uint8_t *)arr40, idx * 4) = 0;

    arr78 = FIELD(uint32_t, self, 0x78);
    vtbl = FIELD(uint32_t, self, 0xa4);
    item = FIELD(uint32_t, (uint8_t *)arr78, idx * 8 + 4);

    return CALL_THIS(FIELD(uint32_t, (uint8_t *)vtbl, 0x94), self + 0xa4,
                     item, 0, 0xff, 0, 0xff, 0);
}
