#include "../decomp.h"

/* apply a per-pixel level op over a clamped rect of a 16-bit surface, or dispatch to a mode-specific blit by mode at +0x74 */
GAME_FN(0x4f64e0, THISCALL, uint32_t, sub_4f64e0, (uint8_t *self, uint32_t param_2, uint32_t param_3)) {
    int32_t buf[4];
    if (CALL(Surface_Lock, self) != 0) {
        return 1;
    }
    switch (FIELD(uint32_t, self, 0x74)) {
    case 3:
    case 4: {
        uint32_t fn = (FIELD(uint32_t, self, 0x74) == 3) ? AT_Pixel16_ApplyLevel : AT_WordTableUpdate_4f6930;
        uint32_t level = param_2 & 0xff;
        uint8_t *s = self + 0xc;
        int32_t *rc = (int32_t *)(uintptr_t)CALL(Rect_Clamp, s, (uint32_t)(uintptr_t)buf, param_3);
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
        CALL(PixelBuf_RemapRect, (param_2 & 0xffffff) | (param_3 & 0xff000000), self + 0xc, param_2 & 0xff, param_3);
        CALL(sub_4ac2b0, self);
        return 0;
    case 6:
        CALL(ImgBuf_RemapRect, (param_2 & 0xffffff) | (param_3 & 0xff000000), self + 0xc, param_2 & 0xff, param_3);
        CALL(sub_4ac2b0, self);
        return 0;
    case 7:
        CALL(Surface_RecolorRect, param_2, self + 0xc, param_2 & 0xff, param_3);
        CALL(sub_4ac2b0, self);
        return 0;
    case 8:
        CALL(PixelRemap_Rect, param_2, self + 0xc, param_2 & 0xff, param_3);
        CALL(sub_4ac2b0, self);
        return 0;
    case 10:
        CALL(Surface_ConvertRect, param_2, self + 0xc, param_2 & 0xff, param_3);
        CALL(sub_4ac2b0, self);
        return 0;
    case 11:
        CALL(Surface_RemapRect_51d0d0, param_2, self + 0xc, param_2 & 0xff, param_3);
        CALL(sub_4ac2b0, self);
        return 0;
    case 12:
        CALL(PixelBuffer_TransformRect, param_2, self + 0xc, param_2 & 0xff, param_3);
        CALL(sub_4ac2b0, self);
        return 0;
    case 13:
        CALL(Surface_RemapRect_51d6b0, param_2, self + 0xc, param_2 & 0xff, param_3);
        CALL(sub_4ac2b0, self);
        return 0;
    default:
        break;
    }
    CALL(sub_4ac2b0, self);
    return 0;
}
