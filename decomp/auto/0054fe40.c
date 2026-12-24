#include "../decomp.h"

/* scaled blit dispatch: direct through object vtable when scaling up, else clip a scaled RECT */
GAME_FN(0x54fe40, CDECLCALL, uint32_t, sub_54fe40,
        (uint32_t p1, uint32_t p2, uint32_t p3, uint32_t p4,
         uint32_t p5, uint32_t p6, uint32_t p7, uint32_t p8)) {
    if ((int32_t)p5 <= 0) {
        return 0;
    }

    if ((int32_t)p5 >= 0x100 && p6 <= 3u) {
        uint32_t vtbl = *(uint32_t *)(uintptr_t)p1;
        switch (p6) {
        case 0:
            return CALL_THIS(*(uint32_t *)(uintptr_t)(vtbl + 0x0c), (void *)(uintptr_t)p1,
                             p2, p3, p4, 0u, 0u, p8);
        case 1:
            return CALL_THIS(*(uint32_t *)(uintptr_t)(vtbl + 0x08), (void *)(uintptr_t)p1,
                             p2, p3, p4, 0u, 0u, p8);
        case 2:
            return CALL_THIS(*(uint32_t *)(uintptr_t)(vtbl + 0x20), (void *)(uintptr_t)p1,
                             p2, p3, p4, p7, 0u, 0u, p8);
        case 3:
            return CALL_THIS(*(uint32_t *)(uintptr_t)(vtbl + 0x4c), (void *)(uintptr_t)p1,
                             p2, p3, p4, 0u, 0u, p8);
        }
    }

    uint32_t src = p2;
    uint32_t scale = p5;
    uint32_t src_vtbl = *(uint32_t *)(uintptr_t)src;
    CALL_THIS(*(uint32_t *)(uintptr_t)(src_vtbl + 0x38), src, &p5, &p2);   /* width and height, into those slots */

    int32_t width = (int32_t)p5;
    int32_t height = (int32_t)p2;
    int32_t mx = (height > width) ? height : width;
    int32_t v = (int32_t)((uint32_t)mx * scale) >> 8;

    int32_t right = v > width ? width : v;
    int32_t bottom = v > height ? height : v;

    uint32_t rect[4];
    CALL_STD(GAME_VAR(uint32_t, 0x5da2ac), rect, 0u, 0u, (uint32_t)right, (uint32_t)bottom);

    if (p6 > 3u) {
        return 0;
    }

    uint32_t dst_vtbl = *(uint32_t *)(uintptr_t)p1;

    switch (p6) {
    case 0:
        CALL_THIS(*(uint32_t *)(uintptr_t)(dst_vtbl + 0x0c), p1,
                  src, p3, p4, rect, 0u, p8);
        return 0;
    case 1:
        CALL_THIS(*(uint32_t *)(uintptr_t)(dst_vtbl + 0x08), p1,
                  src, p3, p4, rect, 0u, p8);
        return 0;
    case 2:
        CALL_THIS(*(uint32_t *)(uintptr_t)(dst_vtbl + 0x20), p1,
                  src, p3, p4, p7, rect, 0u, p8);
        return 0;
    case 3:
        CALL_THIS(*(uint32_t *)(uintptr_t)(dst_vtbl + 0x4c), p1,
                  src, p3, p4, rect, 0u, p8);
        return 0;
    }
    return 0;
}
