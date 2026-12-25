#include "../decomp.h"

/* probes the format-dependent pixel value at (x, y), comparing it with the stored key or returning packed bits */
GAME_FN(0x4aaa50, THISCALL, uint32_t, Surface_GetPixelOpacity, (uint8_t *self, int32_t x, int32_t y)) {
    uint32_t stride;
    uint32_t row;
    uint32_t mode;
    uint32_t result;
    uint8_t *p;

    if (CALL(Surface_Lock, self) != 0) {
        return 0;
    }

    if (x < 0 || y < 0 ||
        x >= FIELD(int32_t, self, 0x20) ||
        y >= FIELD(int32_t, self, 0x24)) {
        CALL(Surface_Unlock, self);
        return 0;
    }

    stride = FIELD(uint32_t, self, 0x14);
    row = FIELD(uint32_t, self, 0x10) + stride * (uint32_t)y;
    mode = FIELD(uint32_t, self, 0x74);

    switch (mode) {
    case 3:
    case 4:
        p = (uint8_t *)(uintptr_t)(row + (uint32_t)x * 2u);
        result = (uint32_t)FIELD(uint16_t, p, 0);
        result = (result != FIELD(uint32_t, self, 0x64)) ? 0xffu : 0u;
        CALL(Surface_Unlock, self);
        return result;

    case 5:
    case 6:
        p = (uint8_t *)(uintptr_t)(row + (uint32_t)x * 3u);
        result = FIELD(uint32_t, p, 0) & 0xffffffu;
        result = (result != FIELD(uint32_t, self, 0x64)) ? 0xffu : 0u;
        CALL(Surface_Unlock, self);
        return result;

    case 7:
    case 8:
        p = (uint8_t *)(uintptr_t)(row + (uint32_t)x * 4u);
        result = FIELD(uint32_t, p, 0);
        result = (result != FIELD(uint32_t, self, 0x64)) ? 0xffu : 0u;
        CALL(Surface_Unlock, self);
        return result;

    case 10:
    case 11:
        p = (uint8_t *)(uintptr_t)(row + 2u + (uint32_t)x * 4u);
        result = (uint32_t)FIELD(uint8_t, p, 0) << 4;
        CALL(Surface_Unlock, self);
        return result;

    case 12:
    case 13:
        p = (uint8_t *)(uintptr_t)(row + 3u + (uint32_t)x * 4u);
        result = (uint32_t)FIELD(uint8_t, p, 0);
        CALL(Surface_Unlock, self);
        return result;

    default:
        CALL(Surface_Unlock, self);
        return 0xffu;
    }
}
