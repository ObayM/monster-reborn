#include "../decomp.h"

/* apply a per-pixel level op over a clamped rect of a 16-bit surface, or dispatch to a mode-specific blit by mode at +0x74 */
GAME_FN(0x4f64e0, THISCALL, uint32_t, sub_4f64e0, (uint8_t *self, uint32_t param_2, uint32_t param_3)) {
    int32_t buf[4];
    if (CALL_THIS(0x4ac200, self) != 0) {
        return 1;
    }
    switch (FIELD(uint32_t, self, 0x74)) {
    case 3:
    case 4: {
        uint32_t fn = (FIELD(uint32_t, self, 0x74) == 3) ? 0x4f6900u : 0x4f6930u;
        uint32_t level = param_2 & 0xff;
        uint8_t *s = self + 0xc;
        int32_t *rc = (int32_t *)(uintptr_t)CALL_THIS(0x496c10, s, (uint32_t)(uintptr_t)buf, param_3);
        uint32_t pitch = FIELD(uint32_t, s, 8);
        uint32_t base = FIELD(uint32_t, s, 4);
        int32_t left = rc[0], top = rc[1], right = rc[2], bottom = rc[3];
        int32_t w = right - left;
        int32_t rem = w & 7;
        int32_t cnt = w >> 3;
        if (top < bottom) {
            uint32_t row = base + (uint32_t)top * pitch + (uint32_t)left * 2u;
            int32_t rows = bottom - top;
            do {
                uint32_t p = row;
                int32_t i;
                for (i = cnt; i > 0; i--) {
                    int32_t k;
                    for (k = 0; k < 8; k++) {
                        CALL_THIS(fn, p + (uint32_t)k * 2u, level);
                    }
                    p += 16;
                }
                for (i = rem; i > 0; i--) {
                    CALL_THIS(fn, p, level);
                    p += 2;
                }
                row += pitch;
                rows--;
            } while (rows != 0);
        }
        break;
    }
    case 5:
        CALL_CDECL(0x51c390, (param_2 & 0xffffff) | (param_3 & 0xff000000), self + 0xc, param_2 & 0xff, param_3);
        CALL_THIS(0x4ac2b0, self);
        return 0;
    case 6:
        CALL_CDECL(0x51c600, (param_2 & 0xffffff) | (param_3 & 0xff000000), self + 0xc, param_2 & 0xff, param_3);
        CALL_THIS(0x4ac2b0, self);
        return 0;
    case 7:
        CALL_CDECL(0x51c870, param_2, self + 0xc, param_2 & 0xff, param_3);
        CALL_THIS(0x4ac2b0, self);
        return 0;
    case 8:
        CALL_CDECL(0x51cae0, param_2, self + 0xc, param_2 & 0xff, param_3);
        CALL_THIS(0x4ac2b0, self);
        return 0;
    case 10:
        CALL_CDECL(0x51cd50, param_2, self + 0xc, param_2 & 0xff, param_3);
        CALL_THIS(0x4ac2b0, self);
        return 0;
    case 11:
        CALL_CDECL(0x51d0d0, param_2, self + 0xc, param_2 & 0xff, param_3);
        CALL_THIS(0x4ac2b0, self);
        return 0;
    case 12:
        CALL_CDECL(0x51d440, param_2, self + 0xc, param_2 & 0xff, param_3);
        CALL_THIS(0x4ac2b0, self);
        return 0;
    case 13:
        CALL_CDECL(0x51d6b0, param_2, self + 0xc, param_2 & 0xff, param_3);
        CALL_THIS(0x4ac2b0, self);
        return 0;
    default:
        break;
    }
    CALL_THIS(0x4ac2b0, self);
    return 0;
}
