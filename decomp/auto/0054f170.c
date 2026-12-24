#include "../decomp.h"

/* Draws arg2 onto arg1 in randomized 4x2 blocks, or does a single full draw when arg5 >= 256. */
GAME_FN(0x54f170, CDECLCALL, uint32_t, sub_54f170,
        (uint32_t arg1, uint32_t arg2, uint32_t arg3, uint32_t arg4,
         int32_t arg5, uint32_t arg6, uint32_t arg7, uint32_t arg8))
{
    if (arg5 <= 0) {
        return 0;
    }

    if (arg5 >= 256 && arg6 <= 3) {
        uint32_t *vtbl = (uint32_t *)*(uint32_t *)arg1;
        switch (arg6) {
        case 0:
            return CALL_THIS(vtbl[3], arg1, arg2, arg3, arg4, 0, 0, arg8);
        case 1:
            return CALL_THIS(vtbl[2], arg1, arg2, arg3, arg4, 0, 0, arg8);
        case 2:
            return CALL_THIS(vtbl[8], arg1, arg2, arg3, arg4, arg7, 0, 0, arg8);
        case 3:
            return CALL_THIS(vtbl[19], arg1, arg2, arg3, arg4, 0, 0, arg8);
        default:
            return 0;
        }
    }

    int32_t width = 0;
    int32_t height = (int32_t)arg2;
    uint32_t *src_vtbl = (uint32_t *)*(uint32_t *)arg2;
    (void)CALL_THIS(src_vtbl[14], arg2, &width, &height);

    if (height <= 0) {
        return 0;
    }

    int32_t y = 0;
    for (;;) {
        int32_t x = 0;

        if (width > 0) {
            for (;;) {
                uint32_t r = CALL_CDECL(0x5c3c02);
                int32_t numerator = (int32_t)(((uint32_t)(height - y - 1)) << 8);
                int32_t quotient = numerator / height;
                int32_t threshold = (int32_t)((uint32_t)quotient +
                                              (uint32_t)arg5 + (uint32_t)arg5 - 0x100u);

                if ((int32_t)(r & 0xffu) <= threshold) {
                    int32_t x_left = x;
                    int32_t y_top = y;
                    int32_t sub_width = 4;
                    int32_t sub_height = 2;
                    int32_t rect[4];

                    if (x_left < 0) {
                        x_left = 0;
                    }
                    if (y_top < 0) {
                        y_top = 0;
                    }

                    if ((int32_t)((uint32_t)x_left + 4u) > width) {
                        sub_width = (int32_t)((uint32_t)width - (uint32_t)x_left);
                    }
                    if ((int32_t)((uint32_t)y_top + 2u) > height) {
                        sub_height = (int32_t)((uint32_t)height - (uint32_t)y_top);
                    }

                    (void)CALL_STD(GAME_VAR(uint32_t, 0x5da2ac),
                                   &rect,
                                   (uint32_t)x_left,
                                   (uint32_t)y_top,
                                   (uint32_t)x_left + (uint32_t)sub_width,
                                   (uint32_t)y_top + (uint32_t)sub_height);

                    switch (arg6) {
                    case 0: {
                        uint32_t *dst_vtbl = (uint32_t *)*(uint32_t *)arg1;
                        (void)CALL_THIS(dst_vtbl[3], arg1, arg2,
                                        (uint32_t)x_left + arg3,
                                        (uint32_t)y_top + arg4,
                                        &rect, 0, arg8);
                        break;
                    }
                    case 1: {
                        uint32_t *dst_vtbl = (uint32_t *)*(uint32_t *)arg1;
                        (void)CALL_THIS(dst_vtbl[2], arg1, arg2,
                                        (uint32_t)x_left + arg3,
                                        (uint32_t)y_top + arg4,
                                        &rect, 0, arg8);
                        break;
                    }
                    case 2: {
                        uint32_t *dst_vtbl = (uint32_t *)*(uint32_t *)arg1;
                        (void)CALL_THIS(dst_vtbl[8], arg1, arg2,
                                        (uint32_t)x_left + arg3,
                                        (uint32_t)y_top + arg4,
                                        arg7, &rect, 0, arg8);
                        break;
                    }
                    case 3: {
                        uint32_t *dst_vtbl = (uint32_t *)*(uint32_t *)arg1;
                        (void)CALL_THIS(dst_vtbl[19], arg1, arg2,
                                        (uint32_t)x_left + arg3,
                                        (uint32_t)y_top + arg4,
                                        &rect, 0, arg8);
                        break;
                    }
                    default:
                        break;
                    }
                }

                x = (int32_t)((uint32_t)x + 4u);
                if (!(x < width)) {
                    break;
                }
            }
        }

        y = (int32_t)((uint32_t)y + 2u);
        if (!(y < height)) {
            break;
        }
    }

    return 0;
}
