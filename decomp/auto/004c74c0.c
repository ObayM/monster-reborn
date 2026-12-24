#include "../decomp.h"

/* repacks an RGB565-style 16-bit color (which leaves the value unchanged) and stores it only if it differs */
GAME_FN(0x4c74c0, THISCALL, void, StoreColor16IfChanged_4c74c0, (void *self, void *dst, void *src)) {
    uint16_t v = FIELD(uint16_t, src, 0);
    if (v != FIELD(uint16_t, self, 0)) {
        uint32_t eax = v;
        uint32_t ecx = (uint32_t)((uint8_t)(v >> 8) & 0xf8);
        uint8_t dl = (uint8_t)(v & 0x1f);

        ecx <<= 5;
        eax = (eax >> 3) & 0xfc;
        ecx |= eax;
        ecx <<= 3;
        ecx |= dl;
        FIELD(uint16_t, dst, 0) = (uint16_t)ecx;
    }
}
