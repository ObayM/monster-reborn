#include "../decomp.h"

/* Draws a source object to a destination object, either directly or in randomized 4x2 blocks. */
GAME_FN(0x54f170, CDECLCALL, uint32_t, sub_54f170,
        (uint32_t arg1, uint32_t arg2, int32_t arg3, int32_t arg4,
         int32_t arg5, uint32_t arg6, uint32_t arg7, uint32_t arg8))
{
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
    uint32_t got_width;
    uint32_t rect[4];

    {
        uint32_t *src_vtbl = (uint32_t *)*(uint32_t *)src_obj;
        /* the height comes back in arg2's slot */
        (void)CALL_THIS(src_vtbl[14], src_obj, &got_width, &arg2);
    }

    int32_t width = (int32_t)got_width;
    int32_t height = (int32_t)arg2;

    for (int32_t y = 0; y < height; y = (int32_t)((uint32_t)y + 2u)) {
        for (int32_t x = 0; x < width; x = (int32_t)((uint32_t)x + 4u)) {
            uint32_t r = CALL_CDECL(0x5c3c02);
            int32_t rlow = (int32_t)(r & 0xffu);
            int32_t numerator = (int32_t)(((uint32_t)height - (uint32_t)y - 1u) << 8);
            int32_t threshold = (int32_t)((uint32_t)(numerator / height) +
                                          (uint32_t)arg5 + (uint32_t)arg5 - 0x100u);

            if (rlow > threshold) {
                continue;
            }

            int32_t sub_width = 4;
            int32_t sub_height = 2;

            if ((int32_t)((uint32_t)x + 4u) > width) {
                sub_width = (int32_t)((uint32_t)width - (uint32_t)x);
            }
            if ((int32_t)((uint32_t)y + 2u) > height) {
                sub_height = (int32_t)((uint32_t)height - (uint32_t)y);
            }

            (void)CALL_STD(GAME_VAR(uint32_t, 0x5da2ac), rect, x, y,
                           (uint32_t)x + (uint32_t)sub_width,
                           (uint32_t)y + (uint32_t)sub_height);

            uint32_t dx = (uint32_t)x + (uint32_t)arg3;
            uint32_t dy = (uint32_t)y + (uint32_t)arg4;

            switch (arg6) {
            case 0: {
                uint32_t *vtbl = (uint32_t *)*(uint32_t *)dst_obj;
                (void)CALL_THIS(vtbl[3], dst_obj, src_obj, dx, dy, rect, 0u, arg8);
                break;
            }
            case 1: {
                uint32_t *vtbl = (uint32_t *)*(uint32_t *)dst_obj;
                (void)CALL_THIS(vtbl[2], dst_obj, src_obj, dx, dy, rect, 0u, arg8);
                break;
            }
            case 2: {
                uint32_t *vtbl = (uint32_t *)*(uint32_t *)dst_obj;
                (void)CALL_THIS(vtbl[8], dst_obj, src_obj, dx, dy, arg7, rect, 0u, arg8);
                break;
            }
            case 3: {
                uint32_t *vtbl = (uint32_t *)*(uint32_t *)dst_obj;
                (void)CALL_THIS(vtbl[19], dst_obj, src_obj, dx, dy, rect, 0u, arg8);
                break;
            }
            default:
                break;
            }
        }
    }

    return 0;
}
