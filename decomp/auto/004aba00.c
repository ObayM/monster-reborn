#include "../decomp.h"

/* allocates the pixel buffer for a surface of the given width/height/format and marks it ready */
GAME_FN(0x4aba00, THISCALL, uint32_t, Surface_Create_4aba00, (uint8_t *self, int32_t width, int32_t height, int32_t format)) {
    uint32_t rect[4];
    uint32_t bmi[11];
    uint32_t bits = 0;
    uint32_t buf;
    uint32_t pitch;
    int i;

    FIELD(int32_t, self, 0x3c) = width;
    FIELD(int32_t, self, 0x40) = height;
    CALL_STD(GAME_VAR(uint32_t, 0x5da2ac), rect, 0, 0, width, height);

    switch (format) {
    case 4:
        if (FIELD(uint8_t, self, 0x7d) == 0) {
            buf = CALL_CDECL(0x54a1d0, (uint32_t)(FIELD(int32_t, self, 0x40) * FIELD(int32_t, self, 0x3c) * 2));
            pitch = (uint32_t)FIELD(int32_t, self, 0x3c) << 1;
        } else {
            uint32_t hdc, dc;
            for (i = 0; i < 11; i++) bmi[i] = 0;
            bmi[1] = (uint32_t)FIELD(int32_t, self, 0x3c);
            bmi[0] = 0x28;
            ((uint16_t *)bmi)[6] = 1;
            bmi[2] = (uint32_t)(-(int32_t)bmi[1]);
            ((uint16_t *)bmi)[7] = 0x10;
            bmi[4] = 0;
            hdc = CALL_STD(GAME_VAR(uint32_t, 0x5da274), 0);
            FIELD(uint32_t, self, 0x34) = CALL_STD(GAME_VAR(uint32_t, 0x5da040), hdc, bmi, 0, &bits, 0, 0);
            CALL_STD(GAME_VAR(uint32_t, 0x5da270), 0, hdc);
            if (FIELD(uint32_t, self, 0x34) == 0) return 1;
            dc = CALL_STD(GAME_VAR(uint32_t, 0x5da044), 0);
            FIELD(uint32_t, self, 0x38) = dc;
            CALL_STD(GAME_VAR(uint32_t, 0x5da048), dc, FIELD(uint32_t, self, 0x34));
            pitch = (uint32_t)FIELD(int32_t, self, 0x3c) << 1;
            buf = bits;
        }
        break;
    case 10:
    case 11:
    case 12:
    case 13:
        buf = CALL_CDECL(0x54a1d0, (uint32_t)(FIELD(int32_t, self, 0x40) * FIELD(int32_t, self, 0x3c) * 4));
        pitch = (uint32_t)FIELD(int32_t, self, 0x3c) << 2;
        break;
    default:
        return 1;
    }

    FIELD(uint32_t, self, 0x10) = buf;
    FIELD(uint32_t, self, 0x14) = pitch;
    FIELD(uint32_t, self, 0x18) = rect[0];
    FIELD(uint32_t, self, 0x1c) = rect[1];
    FIELD(uint32_t, self, 0x20) = rect[2];
    FIELD(uint32_t, self, 0x24) = rect[3];

    FIELD(uint8_t, self, 0xc) = 1;
    FIELD(uint32_t, self, 0x2c) = 0;
    FIELD(uint8_t, self, 0x78) = (format >= 10) ? 1 : 0;
    FIELD(int32_t, self, 0x74) = format;
    FIELD(int32_t, self, 0x2c) = format;
    FIELD(uint8_t, self, 0x7b) = 1;
    CALL_THIS(0x4b1160, self, 0);
    return 0;
}
