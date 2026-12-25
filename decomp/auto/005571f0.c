#include "../decomp.h"

static int32_t Sar16_5571f0(uint32_t v) {
    if (v & 0x80000000u)
        return (int32_t)((v >> 16) | 0xffff0000u);
    return (int32_t)(v >> 16);
}

static uint32_t ShadedArg_5571f0(uint32_t row, uint32_t amount, uint32_t base) {
    int32_t ramp = FIELD(int32_t, (void *)(uintptr_t)0xa52ee8,
                         (uint32_t)((row & 0x3fu) << 5));
    uint32_t product = (uint32_t)ramp * (0xffu - amount);
    return (uint32_t)Sar16_5571f0(product) + base;
}

/* draws one-pixel-high shaded scanlines from a source surface into a destination surface */
GAME_FN(0x5571f0, CDECLCALL, uint32_t, DrawShadedScanlines_5571f0,
        (uint32_t p1, uint32_t p2, uint32_t p3, uint32_t p4,
         uint32_t p5, uint32_t p6, uint32_t p7, uint32_t p8))
{
    if ((int32_t)p5 <= 0)
        return 0;

    if ((int32_t)p5 >= 0x100 && p6 <= 3u) {
        uint32_t vtable = FIELD(uint32_t, (void *)(uintptr_t)p1, 0);
        switch (p6) {
        case 0:
            return CALL_THIS(FIELD(uint32_t, (void *)(uintptr_t)vtable, 0x0c),
                             p1, p2, p3, p4, 0u, 0u, p8);
        case 1:
            return CALL_THIS(FIELD(uint32_t, (void *)(uintptr_t)vtable, 0x08),
                             p1, p2, p3, p4, 0u, 0u, p8);
        case 2:
            return CALL_THIS(FIELD(uint32_t, (void *)(uintptr_t)vtable, 0x20),
                             p1, p2, p3, p4, p7, 0u, 0u, p8);
        case 3:
            return CALL_THIS(FIELD(uint32_t, (void *)(uintptr_t)vtable, 0x4c),
                             p1, p2, p3, p4, 0u, 0u, p8);
        }
        return 0;
    }

    uint8_t *frame = (uint8_t *)guest_frame();
    uint32_t src_vtable = FIELD(uint32_t, (void *)(uintptr_t)p2, 0);
    CALL_THIS(FIELD(uint32_t, (void *)(uintptr_t)src_vtable, 0x38),
              p2,
              (uint32_t)(uintptr_t)(frame + 0x08),
              (uint32_t)(uintptr_t)frame);

    uint8_t flags = GAME_VAR(uint8_t, 0xa52ecb);
    if ((flags & 1u) == 0) {
        GAME_VAR(uint8_t, 0xa52ecb) = (uint8_t)(flags | 1u);
        CALL(Cosines_Init, (void *)(uintptr_t)0xa52eca);
        CALL(sub_5c387c, (const char *)AT_Nothing_557490);
    }

    if (FIELD(int32_t, frame, 0x00) > 0) {
        FIELD(uint32_t, frame, 0x04) = 1u - p4;
        int32_t y = 0;

        do {
            uint32_t width = FIELD(uint32_t, frame, 0x08);
            uint32_t ycoord = (uint32_t)y + p4;
            uint32_t bottom = FIELD(uint32_t, frame, 0x04) + ycoord;

            CALL_STD(GAME_VAR(uint32_t, 0x5da2ac),
                     (uint32_t)(uintptr_t)(frame + 0x0c),
                     0u, (uint32_t)y, width, bottom);

            if (p6 <= 3u) {
                uint32_t dst_vtable = FIELD(uint32_t, (void *)(uintptr_t)p1, 0);
                switch (p6) {
                case 0: {
                    uint32_t shaded = ShadedArg_5571f0((uint32_t)y, p5, p3);
                    CALL_THIS(FIELD(uint32_t, (void *)(uintptr_t)dst_vtable, 0x0c),
                              p1, p2, shaded, ycoord,
                              (uint32_t)(uintptr_t)(frame + 0x0c), 0u, p8);
                    break;
                }
                case 1: {
                    uint32_t shaded = ShadedArg_5571f0((uint32_t)y, p5, p3);
                    CALL_THIS(FIELD(uint32_t, (void *)(uintptr_t)dst_vtable, 0x08),
                              p1, p2, shaded, ycoord,
                              (uint32_t)(uintptr_t)(frame + 0x0c), 0u, p8);
                    break;
                }
                case 2: {
                    uint32_t shaded = ShadedArg_5571f0((uint32_t)y, p5, p3);
                    CALL_THIS(FIELD(uint32_t, (void *)(uintptr_t)dst_vtable, 0x20),
                              p1, p2, shaded, ycoord, p7,
                              (uint32_t)(uintptr_t)(frame + 0x0c), 0u, p8);
                    break;
                }
                case 3: {
                    uint32_t shaded = ShadedArg_5571f0((uint32_t)y, p5, p3);
                    CALL_THIS(FIELD(uint32_t, (void *)(uintptr_t)dst_vtable, 0x4c),
                              p1, p2, shaded, ycoord,
                              (uint32_t)(uintptr_t)(frame + 0x0c), 0u, p8);
                    break;
                }
                }
            }

            y++;
        } while (y < FIELD(int32_t, frame, 0x00));
    }

    return 0;
}
