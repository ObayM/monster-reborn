#include "../decomp.h"

/* dispatches a blit through a vtable, slicing vertically when required */
GAME_FN(0x54e030, CDECLCALL, uint32_t, BlitDispatch_54e030,
        (uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3,
         int32_t a4, uint32_t a5, uint32_t a6, uint32_t a7))
{
    uint8_t *frame = (uint8_t *)guest_frame();

    int32_t p4 = *(int32_t *)(frame + 0x24);
    if (p4 <= 0) return 0;

    uint32_t p5 = *(uint32_t *)(frame + 0x28);
    if (p4 >= 0x100 && p5 <= 3u) {
        uint32_t p0 = *(uint32_t *)(frame + 0x14);
        uint32_t p1 = *(uint32_t *)(frame + 0x18);
        uint32_t p2 = *(uint32_t *)(frame + 0x1c);
        uint32_t p3 = *(uint32_t *)(frame + 0x20);
        uint32_t p6 = *(uint32_t *)(frame + 0x2c);
        uint32_t p7 = *(uint32_t *)(frame + 0x30);
        uint32_t vtbl = *(uint32_t *)p0;

        if (p5 == 0u)
            return CALL_THIS(*(uint32_t *)(vtbl + 0x0c), p0, p1, p2, p3, 0u, 0u, p7);
        if (p5 == 1u)
            return CALL_THIS(*(uint32_t *)(vtbl + 0x08), p0, p1, p2, p3, 0u, 0u, p7);
        if (p5 == 2u)
            return CALL_THIS(*(uint32_t *)(vtbl + 0x20), p0, p1, p2, p3, p6, 0u, 0u, p7);
        return CALL_THIS(*(uint32_t *)(vtbl + 0x4c), p0, p1, p2, p3, 0u, 0u, p7);
    }

    uint32_t p1_orig = *(uint32_t *)(frame + 0x18);
    uint32_t p1_vtbl = *(uint32_t *)p1_orig;
    CALL_THIS(*(uint32_t *)(p1_vtbl + 0x38), p1_orig,
              frame + 0x24, frame + 0x18);

    int32_t height = *(int32_t *)(frame + 0x18);
    if (height > 0) {
        uint32_t p0 = *(uint32_t *)(frame + 0x14);
        uint32_t p7_orig = *(uint32_t *)(frame + 0x30);
        int32_t y = 0;

        do {
            uint32_t nextY = (uint32_t)(y + 1);
            *(uint32_t *)(frame + 0x30) = nextY;

            uint32_t *rect = (uint32_t *)(frame + 0x00);
            int32_t width = *(int32_t *)(frame + 0x24);
            CALL_STD(GAME_VAR(uint32_t, 0x5da2ac),
                     rect, 0, y, width, (int32_t)nextY);

            uint32_t mode = *(uint32_t *)(frame + 0x28);
            uint32_t p2 = *(uint32_t *)(frame + 0x1c);
            uint32_t p3 = *(uint32_t *)(frame + 0x20);
            uint32_t p6 = *(uint32_t *)(frame + 0x2c);
            int32_t curH = *(int32_t *)(frame + 0x18);
            uint32_t computed = (uint32_t)curH - (uint32_t)y + p3 - 1u;
            uint32_t vtbl = *(uint32_t *)p0;

            switch (mode) {
            case 0u:
                CALL_THIS(*(uint32_t *)(vtbl + 0x0c), p0,
                          p1_orig, p2, computed, rect, 0u, p7_orig);
                break;
            case 1u:
                CALL_THIS(*(uint32_t *)(vtbl + 0x08), p0,
                          p1_orig, p2, computed, rect, 0u, p7_orig);
                break;
            case 2u:
                CALL_THIS(*(uint32_t *)(vtbl + 0x20), p0,
                          p1_orig, p2, computed, p6, rect, 0u, p7_orig);
                break;
            case 3u:
                CALL_THIS(*(uint32_t *)(vtbl + 0x4c), p0,
                          p1_orig, p2, computed, rect, 0u, p7_orig);
                break;
            default:
                break;
            }

            y = *(int32_t *)(frame + 0x30);
            height = *(int32_t *)(frame + 0x18);
        } while (y < height);
    }

    return 0;
}
