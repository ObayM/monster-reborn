#include "../decomp.h"

/* Initializes a timer/progress object from a source object's time values (ms split into sec/ms), then calls two virtual methods */
GAME_FN(0x48bc20, THISCALL, uint32_t, VolumeSlider_Init, (uint8_t *self, uint8_t *src)) {
    FIELD(uint8_t *, self, 0x64) = src;
    uint8_t *p = FIELD(uint8_t *, src, 0x8);
    int32_t a = FIELD(int32_t, p, 0x64);
    int32_t b = FIELD(int32_t, p, 0x5c);
    int32_t c = FIELD(int32_t, p, 0x54);
    FIELD(int32_t, self, 0x58) = 0;
    int32_t q = a / 1000;
    FIELD(int32_t, self, 0x5c) = 0xf;
    FIELD(int32_t, self, 0x40) = q;
    FIELD(int32_t, self, 0x44) = q;
    FIELD(int32_t, self, 0x48) = a % 1000;
    FIELD(int32_t, self, 0x4c) = (b / 1000 - c / 1000) - q;
    FIELD(int32_t, self, 0x60) = 1;
    FIELD(uint8_t, self, 0x50) = 1;
    FIELD(int32_t, self, 0x34) = -1;
    if (FIELD(uint8_t, self, 0x3c) != 1) {
        FIELD(uint8_t, self, 0x3c) = 1;
        FIELD(int32_t, self, 0x34) = -1;
    }
    uint8_t *p2 = FIELD(uint8_t *, src, 0x8);
    int32_t t = FIELD(int32_t, p2, 0x54);
    uint32_t *vt = FIELD(uint32_t *, self, 0);
    CALL_THIS(vt[1], self, (uint32_t)(t / 1000), (uint32_t)(t % 1000));
    vt = FIELD(uint32_t *, self, 0);
    return CALL_THIS(vt[3], self, 0, 0);
}
