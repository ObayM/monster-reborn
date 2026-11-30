#include "../decomp.h"

/* Allocates/creates the pixel buffer (DIB section or heap) for a bitmap surface and sets up its row table and rect info */
GAME_FN(0x496ab0, THISCALL, uint32_t, Surface_Create_496ab0, (uint8_t *self, int32_t width, int32_t height)) {
    uint32_t bmi[11];
    uint32_t hdc, dc;
    uint32_t i, p;
    uint8_t *rect;
    uint8_t *dst;
    int32_t k;

    CALL_THIS(0x497550, self);
    if (!(width > 0) || !(height > 0)) {
        return 1;
    }
    for (k = 0; k < 11; k++) bmi[k] = 0;
    if (FIELD(uint8_t, self, 0x58) != 0) {
        bmi[0] = 0x28;
        bmi[1] = (uint32_t)width;
        bmi[2] = (uint32_t)(-height);
        bmi[3] = 0x00200001;
        bmi[4] = 0;
        hdc = CALL_STD(GAME_VAR(uint32_t, 0x5da274), 0);
        FIELD(uint32_t, self, 0x5c) = CALL_STD(GAME_VAR(uint32_t, 0x5da040), hdc, (uint32_t)bmi, 0, (uint32_t)(self + 8), 0, 0);
        CALL_STD(GAME_VAR(uint32_t, 0x5da270), 0, hdc);
        if (FIELD(uint32_t, self, 0x5c) == 0) {
            return 1;
        }
        dc = CALL_STD(GAME_VAR(uint32_t, 0x5da044), 0);
        FIELD(uint32_t, self, 0x60) = dc;
        CALL_STD(GAME_VAR(uint32_t, 0x5da048), dc, FIELD(uint32_t, self, 0x5c));
    } else {
        p = CALL_CDECL(0x54a1d0, (uint32_t)(width * height * 4 + 7));
        FIELD(uint32_t, self, 4) = p;
        FIELD(uint32_t, self, 8) = (p + 7) & 0xfffffff8u;
    }
    rect = self + 0xc;
    CALL_STD(GAME_VAR(uint32_t, 0x5da2ac), (uint32_t)rect, 0, 0, (uint32_t)width, (uint32_t)height);
    FIELD(uint32_t, self, 0x28) = FIELD(uint32_t, self, 0x14) << 2;
    CALL_THIS(0x47f8d0, self + 0x1c, (uint32_t)height);
    p = FIELD(uint32_t, self, 8);
    for (i = 0; (int32_t)i < height; ) {
        FIELD(uint32_t, FIELD(uint32_t, self, 0x20), i * 4) = p;
        p += FIELD(uint32_t, self, 0x28);
        i++;
    }
    {
        uint32_t stride = FIELD(uint32_t, self, 0x28);
        FIELD(uint32_t, self, 0x30) = FIELD(uint32_t, self, 8);
        FIELD(uint32_t, self, 0x34) = stride;
    }
    dst = self + 0x38;
    FIELD(uint32_t, dst, 0) = FIELD(uint32_t, rect, 0);
    FIELD(uint32_t, dst, 4) = FIELD(uint32_t, rect, 4);
    FIELD(uint32_t, dst, 8) = FIELD(uint32_t, rect, 8);
    {
        uint32_t last = FIELD(uint32_t, rect, 0xc);
        FIELD(uint8_t, self, 0x2c) = 1;
        FIELD(uint32_t, self, 0x4c) = 0;
        FIELD(uint32_t, dst, 0xc) = last;
    }
    return 0;
}
