#include "../pictures.h"

/* draws a picture from a file on a device context, whichever way it was loaded: a bitmap, an IPicture or the JPEG decoder. 1 if it worked */
GAME_FN(0x5469b0, THISCALL, uint32_t, DrawFile_5469b0, (uint8_t *self, uint32_t dc))
{
    int w, h;
    CALL_THIS(VIRTUAL(self, 4), self, &w, &h);
    uint32_t bitmap = FIELD(uint32_t, self, 8), pic = FIELD(uint32_t, self, 0x10);
    if (bitmap) {
        uint32_t tall = FIELD(uint32_t, bitmap, 8), wide = FIELD(uint32_t, bitmap, 4);
        return CALL_STD(GAME_VAR(uint32_t, 0x5da01c), dc, 0, 0, wide, tall, 0, 0, 0, tall, FIELD(uint32_t, self, 0xc), bitmap, 0) == 0;
    }
    if (pic) {
        int wide, tall;
        CALL_STD(VIRTUAL(pic, 0x18), pic, &wide);
        CALL_STD(VIRTUAL(FIELD(uint32_t, self, 0x10), 0x1c), FIELD(uint32_t, self, 0x10), &tall);
        pic = FIELD(uint32_t, self, 0x10);
        return CALL_STD(VIRTUAL(pic, 0x20), pic, dc, 0, 0, w, h, 0, tall, wide, -tall, 0) != 0;
    }
    if (!FIELD(uint32_t, self, 0x14)) return 1;
    CALL_THIS(VIRTUAL(self, 0x28), self);
    uint32_t file = FIELD(uint32_t, self, 0x24);
    uint32_t *bits = &FIELD(uint32_t, self, 0x28), *info = &FIELD(uint32_t, self, 0x2c);
    guest_shift(-20);
    uint32_t size = CALL_THIS(VIRTUAL(file, 0x30), file);
    guest_shift(-4);
    uint32_t data = CALL_THIS(VIRTUAL(file, 0x2c), file);
    guest_shift(24);
    if (CALL_STD(FIELD(uint32_t, self, 0x20), data, size, 1, info, bits, 0, 0)) { CALL_THIS(VIRTUAL(self, 0x10), self); return 1; }
    uint32_t lock = GAME_VAR(uint32_t, 0x5da088);
    uint32_t header = CALL_STD(lock, *info), pixels = CALL_STD(lock, *bits);
    uint32_t drawn = CALL_STD(GAME_VAR(uint32_t, 0x5da01c), dc, 0, 0, w, h, 0, 0, 0, h, pixels, header, 0);
    if (!drawn) CALL_THIS(VIRTUAL(self, 0x10), self);
    uint32_t unlock = GAME_VAR(uint32_t, 0x5da084);
    CALL_STD(unlock, *info);
    CALL_STD(unlock, *bits);
    CALL_THIS(VIRTUAL(self, 0x28), self);
    return !drawn;
}
