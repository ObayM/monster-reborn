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

    uint8_t *frame = (uint8_t *)guest_frame();

    uint32_t src_vtbl = *(uint32_t *)(uintptr_t)p2;
    CALL_THIS(*(uint32_t *)(uintptr_t)(src_vtbl + 0x38), (void *)(uintptr_t)p2,
              (void *)(frame + 0x2c), (void *)(frame + 0x20));

    int32_t a = *(int32_t *)(frame + 0x20);
    int32_t b = *(int32_t *)(frame + 0x2c);
    int32_t mx = (a > b) ? a : b;

    uint32_t prod = (uint32_t)mx * p5;
    int32_t v;
    if (prod & 0x80000000u) {
        v = (int32_t)((prod >> 8) | 0xff000000u);
    } else {
        v = (int32_t)(prod >> 8);
    }

    int32_t right = v;
    if (v > b) {
        right = b;
    }
    int32_t bottom = v;
    if (v > a) {
        bottom = a;
    }

    CALL_STD(GAME_VAR(uint32_t, 0x5da2ac), (void *)(frame + 8), 0u, 0u,
             (uint32_t)right, (uint32_t)bottom);

    if (p6 > 3u) {
        return 0;
    }

    uint32_t arg1 = *(uint32_t *)(frame + 0x1c);
    uint32_t arg3 = *(uint32_t *)(frame + 0x24);
    uint32_t arg4 = *(uint32_t *)(frame + 0x28);
    uint32_t arg7 = *(uint32_t *)(frame + 0x34);
    uint32_t arg8 = *(uint32_t *)(frame + 0x38);
    uint32_t dst_vtbl = *(uint32_t *)(uintptr_t)arg1;

    switch (p6) {
    case 0:
        CALL_THIS(*(uint32_t *)(uintptr_t)(dst_vtbl + 0x0c), (void *)(uintptr_t)arg1,
                  p2, arg3, arg4, (void *)(frame + 8), 0u, arg8);
        return 0;
    case 1:
        CALL_THIS(*(uint32_t *)(uintptr_t)(dst_vtbl + 0x08), (void *)(uintptr_t)arg1,
                  p2, arg3, arg4, (void *)(frame + 8), 0u, arg8);
        return 0;
    case 2:
        CALL_THIS(*(uint32_t *)(uintptr_t)(dst_vtbl + 0x20), (void *)(uintptr_t)arg1,
                  p2, arg3, arg4, arg7, (void *)(frame + 8), 0u, arg8);
        return 0;
    case 3:
        CALL_THIS(*(uint32_t *)(uintptr_t)(dst_vtbl + 0x4c), (void *)(uintptr_t)arg1,
                  p2, arg3, arg4, (void *)(frame + 8), 0u, arg8);
        return 0;
    }
    return 0;
}
