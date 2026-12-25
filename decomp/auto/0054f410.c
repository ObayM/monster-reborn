#include "../decomp.h"

/* reads one entry of an object's vtable */
static uint32_t GetVtblEntry_54f410(uint32_t obj, uint32_t slot) {
    uint32_t vtbl = FIELD(uint32_t, (void *)obj, 0);
    return FIELD(uint32_t, (void *)vtbl, slot);
}

/* draws sparse 4x2 rectangles from src onto dst; at full progress draws the whole area directly */
GAME_FN(0x54f410, CDECLCALL, uint32_t, Wipe_SpecksFromBottom,
        (uint32_t dst, uint32_t src, uint32_t offset_x, uint32_t offset_y,
         uint32_t progress, uint32_t mode, uint32_t param, uint32_t data))
{
    if ((int32_t)progress <= 0) {
        return 0;
    }

    if ((int32_t)progress >= 0x100) {
        switch (mode) {
        case 0:
            return CALL_THIS(GetVtblEntry_54f410(dst, 0x0c), dst,
                             src, offset_x, offset_y, 0u, 0u, data);
        case 1:
            return CALL_THIS(GetVtblEntry_54f410(dst, 0x08), dst,
                             src, offset_x, offset_y, 0u, 0u, data);
        case 2:
            return CALL_THIS(GetVtblEntry_54f410(dst, 0x20), dst,
                             src, offset_x, offset_y, param, 0u, 0u, data);
        case 3:
            return CALL_THIS(GetVtblEntry_54f410(dst, 0x4c), dst,
                             src, offset_x, offset_y, 0u, 0u, data);
        }
    }

    /* the scratch values sit on the original stack frame; addresses of some escape into the calls below */
    uint8_t *frame = (uint8_t *)guest_frame();

    FIELD(uint32_t, frame, 0x04) = 0;
    FIELD(uint32_t, frame, 0x08) = 0;
    FIELD(uint32_t, frame, 0x28) = src;

    CALL_THIS(GetVtblEntry_54f410(src, 0x38), src,
              (uint32_t)(frame + 0x04), (uint32_t)(frame + 0x28));

    int32_t height = (int32_t)FIELD(uint32_t, frame, 0x28);
    FIELD(uint32_t, frame, 0x00) = 0;
    if (height <= 0) {
        return 0;
    }

    int32_t width = (int32_t)FIELD(uint32_t, frame, 0x04);
    int32_t y = 0;

    do {
        int32_t x = 0;
        FIELD(uint32_t, frame, 0x24) = 0;

        if (width > 0) {
            FIELD(uint32_t, frame, 0x08) = (uint32_t)y << 8;

            do {
                uint32_t roll_raw = CALL(Rand_Next);
                int32_t roll = (int32_t)(roll_raw & 0xffu);

                int32_t pos = (int32_t)FIELD(uint32_t, frame, 0x08);
                int32_t threshold = (int32_t)((uint32_t)(pos / height) + (progress + progress - 0x100u));

                if (roll <= threshold) {
                    FIELD(uint32_t, frame, 0x0c) = 4;

                    int32_t left = x;
                    if (left < 0) {
                        left = 0;
                    }
                    int32_t top = y;
                    if (top < 0) {
                        top = 0;
                    }

                    int32_t span_w;
                    if (left + 4 <= width) {
                        span_w = 4;
                    } else {
                        span_w = width - left;
                    }

                    int32_t span_h;
                    if (top + 2 <= height) {
                        span_h = 2;
                    } else {
                        span_h = height - top;
                    }

                    uint32_t right = (uint32_t)left + (uint32_t)span_w;
                    uint32_t bottom = (uint32_t)top + (uint32_t)span_h;

                    WIN32(SetRect, (uint32_t)(frame + 0x10),
                          (uint32_t)left, (uint32_t)top, right, bottom);

                    if (mode <= 3) {
                        uint32_t x_arg = (uint32_t)left + offset_x;
                        uint32_t y_arg = (uint32_t)top + offset_y;

                        switch (mode) {
                        case 0:
                            CALL_THIS(GetVtblEntry_54f410(dst, 0x0c), dst, src, x_arg, y_arg,
                                      (uint32_t)(frame + 0x10), 0u, data);
                            break;
                        case 1:
                            CALL_THIS(GetVtblEntry_54f410(dst, 0x08), dst, src, x_arg, y_arg,
                                      (uint32_t)(frame + 0x10), 0u, data);
                            break;
                        case 2:
                            CALL_THIS(GetVtblEntry_54f410(dst, 0x20), dst, src, x_arg, y_arg, param,
                                      (uint32_t)(frame + 0x10), 0u, data);
                            break;
                        case 3:
                            CALL_THIS(GetVtblEntry_54f410(dst, 0x4c), dst, src, x_arg, y_arg,
                                      (uint32_t)(frame + 0x10), 0u, data);
                            break;
                        }
                    }
                }

                x += 4;
                FIELD(uint32_t, frame, 0x24) = (uint32_t)x;
            } while (x < width);
        }

        y += 2;
        FIELD(uint32_t, frame, 0x00) = (uint32_t)y;
    } while (y < height);

    return 0;
}
