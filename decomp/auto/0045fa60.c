#include "../decomp.h"

/* Draws a centered banner/overlay image pair (two or three sprites) through the draw object's vtable */
static uint32_t Mk_45fa60(uint8_t *self, uint32_t val) {
    uint8_t *o = FIELD(uint8_t *, self, 0x60);
    uint8_t *s = self + 0x10;
    uint32_t tmp = val;
    CALL_THIS(((uint32_t *)FIELD(uint32_t, o, 0))[0], o, (uint32_t)(uintptr_t)&tmp);
    CALL_THIS(((uint32_t *)FIELD(uint32_t, s, 0))[2], s, tmp, 0xffffffff);
    FIELD(uint32_t *, s, 0x28)[tmp] = 0;
    return tmp;
}

static uint8_t *Img_45fa60(uint8_t *self, uint32_t id) {
    uint8_t *s = self + 0x10;
    uint8_t *tbl = FIELD(uint8_t *, s, 0x60);
    return FIELD(uint8_t *, tbl, id * 8 + 4);
}

static void Size_45fa60(uint8_t *img, int32_t *p1, int32_t *p2) {
    CALL_THIS(((uint32_t *)FIELD(uint32_t, img, 0))[0x38 / 4], img,
              (uint32_t)(uintptr_t)p1, (uint32_t)(uintptr_t)p2);
}

GAME_FN(0x45fa60, THISCALL, void, sub_45fa60, (uint8_t *self, uint8_t *a, uint32_t b)) {
    int32_t mode = FIELD(int32_t, self, 0xa0);
    int32_t v, w, h, y;
    uint8_t flag;
    uint32_t tmp, c;
    uint8_t *img;
    uint32_t avt;

    if (mode < 3) return;
    v = 0x100;
    if (mode == 3) {
        int32_t t = FIELD(int32_t, self, 0xa8);
        int32_t s = t >> 31;
        v = (t ^ s) - s;
    }
    flag = 0;
    if (mode > 4 || (mode == 4 && FIELD(int32_t, self, 0xa8) > 8)) flag = 1;
    CALL_THIS(((uint32_t *)FIELD(uint32_t, a, 0))[0x44 / 4], a, b);

    if (v == 0x100) {
        uint32_t add;
        int32_t d0;
        y = 0;
        add = (flag && FIELD(int32_t, self, 0xd0) == 1) ? 1 : 0;
        c = add + (FIELD(int32_t, self, 0xc4) % 3) * 5 + 0xd;
        tmp = Mk_45fa60(self, c);
        img = Img_45fa60(self, tmp);
        Size_45fa60(img, &w, &h);
        tmp = Mk_45fa60(self, c);
        img = Img_45fa60(self, tmp);
        avt = FIELD(uint32_t, a, 0);
        CALL_THIS(((uint32_t *)avt)[0x4c / 4], a, (uint32_t)(uintptr_t)img,
                  400 - w / 2, FIELD(int32_t, self, 0x100) - h + 0x20, 0, 0, 0);
        d0 = FIELD(int32_t, self, 0xd0);
        if (d0 == 1) {
            y = FIELD(int32_t, self, 0x100) - h / 2 + 0x20;
        }
        add = (flag && d0 == 2) ? 1 : 0;
        c = add + (FIELD(int32_t, self, 0xc8) % 3) * 5 + 0xd;
        tmp = Mk_45fa60(self, c);
        img = Img_45fa60(self, tmp);
        Size_45fa60(img, &w, &h);
        tmp = Mk_45fa60(self, c);
        img = Img_45fa60(self, tmp);
        CALL_CDECL(0x422c00, a, img, 0x190, h / 2 + FIELD(int32_t, self, 0xf4) - 0x20,
                   0x100, 0x10000, 0x10000, 0x100);
        if (FIELD(int32_t, self, 0xd0) == 2) {
            y = h / 2 + FIELD(int32_t, self, 0xf4) - 0x20;
        }
        if (flag && y != 0) {
            tmp = Mk_45fa60(self, 0x1c);
            img = Img_45fa60(self, tmp);
            Size_45fa60(img, &w, &h);
            tmp = Mk_45fa60(self, 0x1c);
            img = Img_45fa60(self, tmp);
            avt = FIELD(uint32_t, a, 0);
            CALL_THIS(((uint32_t *)avt)[0x4c / 4], a, (uint32_t)(uintptr_t)img,
                      400 - w / 2, y - h / 2, 0, 0, 0);
        }
        return;
    }

    if (v > 0x80) {
        int32_t half = 0, vm, t, x;
        int32_t w2, h2, rem;
        rem = FIELD(int32_t, self, 0xc4) % 3;
        c = rem * 5 + 0xd;
        tmp = Mk_45fa60(self, c);
        img = Img_45fa60(self, tmp);
        Size_45fa60(img, &w, &h);
        tmp = Mk_45fa60(self, c);
        half = v / 2;
        vm = v - 0x80;
        t = vm * h;
        x = 0x80 - half;
        img = Img_45fa60(self, tmp);
        CALL_CDECL(0x422a20, a, img, 0x190,
                   FIELD(int32_t, self, 0x100) - (t / 128) + h / 2 + 0x20,
                   x, 0x10000, 0x10000, b);
        rem = FIELD(int32_t, self, 0xc8) % 3;
        c = rem * 5 + 0xd;
        tmp = Mk_45fa60(self, c);
        img = Img_45fa60(self, tmp);
        Size_45fa60(img, &w2, &h2);
        tmp = Mk_45fa60(self, c);
        t = vm * h2;
        img = Img_45fa60(self, tmp);
        CALL_CDECL(0x422a20, a, img, 0x190,
                   (t / 128) + FIELD(int32_t, self, 0xf4) + h2 / 2 - h2 - 0x20,
                   0x180 - half, 0x10000, 0x10000, b);
    }
}
