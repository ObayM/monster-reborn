#include "../decomp.h"

/* Draws a centered banner/overlay image pair (two or three sprites) through the draw object's vtable */
/* the index slot and both sizes are variables because the callees may or may not write them */
static void Frame_45fa60(uint8_t *self, uint32_t *slot, uint32_t frame) {
    uint8_t *list = self + 0x10;
    uint32_t dir = FIELD(uint32_t, list, 0x50);
    *slot = frame;
    CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, dir, 0), 0), dir, slot);
    CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, list, 0), 8), list, *slot, 0xffffffff);
    FIELD(uint32_t, FIELD(uint32_t, list, 0x28), *slot * 4) = 0;
}

static uint32_t Img_45fa60(uint8_t *self, uint32_t slot) {
    return FIELD(uint32_t, FIELD(uint32_t, self, 0x70), slot * 8 + 4);
}

static void Size_45fa60(uint8_t *self, uint32_t slot, int32_t *w, int32_t *h) {
    uint32_t img = Img_45fa60(self, slot);
    CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, img, 0), 0x38), img, w, h);
}

GAME_FN(0x45fa60, THISCALL, void, Janken_DrawHands, (uint8_t *self, uint32_t a, uint32_t b)) {
    int32_t mode = FIELD(int32_t, self, 0xa0);
    uint32_t slot;

    if (mode < 3) return;
    int32_t v = 0x100;
    if (mode == 3) {
        v = FIELD(int32_t, self, 0xa8);
        if (v < 0) v = (int32_t)(0u - (uint32_t)v);
    }
    int flag = mode > 4 || (mode == 4 && FIELD(int32_t, self, 0xa8) > 8);
    CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, a, 0), 0x44), a, b);

    if (v == 0x100) {
        /* the sizes start as whatever their slots held */
        int32_t w = v, h = (int32_t)b;
        int32_t y = 0;
        uint32_t add = (flag && FIELD(int32_t, self, 0xd0) == 1) ? 1 : 0;
        uint32_t frame = add + (FIELD(int32_t, self, 0xc4) % 3) * 5 + 0xd;
        Frame_45fa60(self, &slot, frame);
        Size_45fa60(self, slot, &w, &h);
        Frame_45fa60(self, &slot, frame);
        CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, a, 0), 0x4c), a, Img_45fa60(self, slot),
                  400 - w / 2, FIELD(int32_t, self, 0x100) - h + 0x20, 0, 0, 0);
        int32_t d0 = FIELD(int32_t, self, 0xd0);
        if (d0 == 1) {
            y = FIELD(int32_t, self, 0x100) - h / 2 + 0x20;
        }
        add = (flag && d0 == 2) ? 1 : 0;
        frame = add + (FIELD(int32_t, self, 0xc8) % 3) * 5 + 0xd;
        Frame_45fa60(self, &slot, frame);
        Size_45fa60(self, slot, &w, &h);
        Frame_45fa60(self, &slot, frame);
        CALL(Sprite_DrawBlendedRotated, a, Img_45fa60(self, slot), 0x190, h / 2 + FIELD(int32_t, self, 0xf4) - 0x20,
                   0x100, 0x10000, 0x10000, 0x100);
        if (FIELD(int32_t, self, 0xd0) == 2) {
            y = h / 2 + FIELD(int32_t, self, 0xf4) - 0x20;
        }
        if (flag && y != 0) {
            Frame_45fa60(self, &slot, 0x1c);
            Size_45fa60(self, slot, &w, &h);
            Frame_45fa60(self, &slot, 0x1c);
            CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, a, 0), 0x4c), a, Img_45fa60(self, slot),
                      400 - w / 2, y - h / 2, 0, 0, 0);
        }
    } else if (v > 0x80) {
        int32_t w, h;
        uint32_t frame = (FIELD(int32_t, self, 0xc4) % 3) * 5 + 0xd;
        Frame_45fa60(self, &slot, frame);
        Size_45fa60(self, slot, &w, &h);
        Frame_45fa60(self, &slot, frame);
        int32_t half = v / 2;
        int32_t vm = v - 0x80;
        int32_t t = (int32_t)((uint32_t)vm * (uint32_t)h) / 128;
        CALL(Surface_DrawRotated, a, Img_45fa60(self, slot), 0x190,
                   FIELD(int32_t, self, 0x100) - t + h / 2 + 0x20,
                   0x80 - half, 0x10000, 0x10000, b);
        frame = (FIELD(int32_t, self, 0xc8) % 3) * 5 + 0xd;
        Frame_45fa60(self, &slot, frame);
        Size_45fa60(self, slot, &w, &h);
        Frame_45fa60(self, &slot, frame);
        t = (int32_t)((uint32_t)vm * (uint32_t)h) / 128;
        CALL(Surface_DrawRotated, a, Img_45fa60(self, slot), 0x190,
                   t + FIELD(int32_t, self, 0xf4) + h / 2 - h - 0x20,
                   0x180 - half, 0x10000, 0x10000, b);
    }
}
