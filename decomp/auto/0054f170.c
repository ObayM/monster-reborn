#include "../decomp.h"

/* Draws a source object to a destination object, either directly or in randomized 4x2 blocks. */
GAME_FN(0x54f170, CDECLCALL, uint32_t, sub_54f170,
        (uint32_t arg1, uint32_t arg2, int32_t arg3, int32_t arg4,
         int32_t arg5, uint32_t arg6, uint32_t arg7, uint32_t arg8))
{
    uint8_t *frame = (uint8_t *)guest_frame();

    if (arg5 <= 0) {
        return 0;
    }

    if (arg5 >= 256 && arg6 <= 3u) {
        uint32_t *vtbl;
        switch (arg6) {
        case 0:
            vtbl = (uint32_t *)*(uint32_t *)arg1;
            return CALL_THIS(vtbl[3], arg1, arg2, (uint32_t)arg3, (uint32_t)arg4,
                             0u, 0u, arg8);
        case 1:
            vtbl = (uint32_t *)*(uint32_t *)arg1;
            return CALL_THIS(vtbl[2], arg1, arg2, (uint32_t)arg3, (uint32_t)arg4,
                             0u, 0u, arg8);
        case 2:
            vtbl = (uint32_t *)*(uint32_t *)arg1;
            return CALL_THIS(vtbl[8], arg1, arg2, (uint32_t)arg3, (uint32_t)arg4,
                             arg7, 0u, 0u, arg8);
        case 3:
            vtbl = (uint32_t *)*(uint32_t *)arg1;
            return CALL_THIS(vtbl[19], arg1, arg2, (uint32_t)arg3, (uint32_t)arg4,
                             0u, 0u, arg8);
        }
    }

    uint32_t dst_obj = arg1;
    uint32_t src_obj = arg2;

    {
        uint32_t *src_vtbl = (uint32_t *)*(uint32_t *)src_obj;
        (void)CALL_THIS(src_vtbl[14], src_obj,
                        (uint32_t)(uintptr_t)(frame + 0x04),
                        (uint32_t)(uintptr_t)(frame + 0x24));
    }

    int32_t height = *(int32_t *)(frame + 0x24);
    *(int32_t *)(frame + 0x00) = 0;
    if (height <= 0) {
        return 0;
    }

    int32_t width = *(int32_t *)(frame + 0x04);
    int32_t y = 0;

    for (;;) {
        int32_t x = 0;
        *(int32_t *)(frame + 0x20) = 0;

        if (width > 0) {
            for (;;) {
                uint32_t r = CALL_CDECL(0x5c3c02);
                int32_t rlow = (int32_t)(r & 0xffu);
                uint32_t base = (uint32_t)height - (uint32_t)y - 1u;
                int32_t numerator = (int32_t)(base << 8);
                int32_t quotient = numerator / height;
                int32_t threshold = (int32_t)((uint32_t)quotient +
                                              (uint32_t)arg5 +
                                              (uint32_t)arg5 - 0x100u);

                if (rlow <= threshold) {
                    int32_t x_left = x;
                    int32_t y_top = y;
                    int32_t sub_height = 2;
                    int32_t sub_width;
                    int32_t right;
                    int32_t bottom;

                    *(int32_t *)(frame + 0x08) = 4;

                    if (x_left < 0) {
                        x_left = 0;
                    }
                    if (y_top < 0) {
                        y_top = 0;
                    }

                    if ((int32_t)((uint32_t)x_left + 4u) > width) {
                        *(int32_t *)(frame + 0x08) =
                            (int32_t)((uint32_t)width - (uint32_t)x_left);
                    }
                    if ((int32_t)((uint32_t)y_top + 2u) > height) {
                        sub_height = (int32_t)((uint32_t)height - (uint32_t)y_top);
                    }

                    sub_width = *(int32_t *)(frame + 0x08);
                    right = (int32_t)((uint32_t)x_left + (uint32_t)sub_width);
                    bottom = (int32_t)((uint32_t)y_top + (uint32_t)sub_height);

                    (void)CALL_STD(GAME_VAR(uint32_t, 0x5da2ac),
                                   (uint32_t)(uintptr_t)(frame + 0x0c),
                                   (uint32_t)x_left,
                                   (uint32_t)y_top,
                                   (uint32_t)right,
                                   (uint32_t)bottom);

                    switch (arg6) {
                    case 0: {
                        uint32_t *vtbl = (uint32_t *)*(uint32_t *)dst_obj;
                        (void)CALL_THIS(vtbl[3], dst_obj, src_obj,
                                        (uint32_t)x_left + (uint32_t)arg3,
                                        (uint32_t)y_top + (uint32_t)arg4,
                                        (uint32_t)(uintptr_t)(frame + 0x0c),
                                        0u, arg8);
                        break;
                    }
                    case 1: {
                        uint32_t *vtbl = (uint32_t *)*(uint32_t *)dst_obj;
                        (void)CALL_THIS(vtbl[2], dst_obj, src_obj,
                                        (uint32_t)x_left + (uint32_t)arg3,
                                        (uint32_t)y_top + (uint32_t)arg4,
                                        (uint32_t)(uintptr_t)(frame + 0x0c),
                                        0u, arg8);
                        break;
                    }
                    case 2: {
                        uint32_t *vtbl = (uint32_t *)*(uint32_t *)dst_obj;
                        (void)CALL_THIS(vtbl[8], dst_obj, src_obj,
                                        (uint32_t)x_left + (uint32_t)arg3,
                                        (uint32_t)y_top + (uint32_t)arg4,
                                        arg7,
                                        (uint32_t)(uintptr_t)(frame + 0x0c),
                                        0u, arg8);
                        break;
                    }
                    case 3: {
                        uint32_t *vtbl = (uint32_t *)*(uint32_t *)dst_obj;
                        (void)CALL_THIS(vtbl[19], dst_obj, src_obj,
                                        (uint32_t)x_left + (uint32_t)arg3,
                                        (uint32_t)y_top + (uint32_t)arg4,
                                        (uint32_t)(uintptr_t)(frame + 0x0c),
                                        0u, arg8);
                        break;
                    }
                    default:
                        break;
                    }
                }

                x = *(int32_t *)(frame + 0x20);
                x = (int32_t)((uint32_t)x + 4u);
                *(int32_t *)(frame + 0x20) = x;
                if (!(x < width)) {
                    break;
                }
            }
        }

        y = (int32_t)((uint32_t)y + 2u);
        *(int32_t *)(frame + 0x00) = y;
        if (!(y < height)) {
            break;
        }
    }

    return 0;
}
