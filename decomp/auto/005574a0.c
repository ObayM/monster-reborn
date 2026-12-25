#include "../types/std.h"

static uint32_t Sar16(uint32_t x) {
    return (x & 0x80000000u) ? ~((~x) >> 16) : (x >> 16);
}

/* draws scanlines of a source region using the selected alpha/blend mode */
GAME_FN(0x5574a0, CDECLCALL, uint32_t, Wipe_SwayRows3,
        (void *dst, void *src, uint32_t x, uint32_t y, int32_t alpha, uint32_t mode,
         uint32_t arg7, uint32_t arg8))
{
    uint8_t *frame = (uint8_t *)guest_frame();

    if (alpha <= 0) return 0;

    /* an opaque source with one of the plain modes draws in a single call */
    if (alpha >= 256 && mode <= 3) {
        switch (mode) {
        case 0:
            return VCALL(dst, 0x0c, src, x, y, 0u, 0u, arg8);
        case 1:
            return VCALL(dst, 0x08, src, x, y, 0u, 0u, arg8);
        case 2:
            return VCALL(dst, 0x20, src, x, y, arg7, 0u, 0u, arg8);
        case 3:
            return VCALL(dst, 0x4c, src, x, y, 0u, 0u, arg8);
        }
    }

    /* the source reports its size: width into frame+0x08, height into frame+0x04 */
    VCALL(src, 0x38, frame + 0x08, frame + 0x04);

    uint8_t flags = GAME_VAR(uint8_t, 0x00a52ec9);
    if ((flags & 1u) == 0) {
        GAME_VAR(uint8_t, 0x00a52ec9) = flags | 1u;
        CALL(Cosines_Init, (void *)(uintptr_t)0x00a52ec8);
        CALL(Exit_Register, AT_Cosines_Destruct4);
    }

    *(uint32_t *)(frame + 0x30) = 0;
    if ((int32_t)*(uint32_t *)(frame + 0x04) <= 0) return 0;

    uint32_t phase = 0xffffff00u;
    *(uint32_t *)(frame + 0x2c) = 1u - y;

    for (;;) {
        uint32_t top = *(uint32_t *)(frame + 0x30);
        WIN32(SetRect, frame + 0x0c, 0u, top, *(uint32_t *)(frame + 0x08),
              *(uint32_t *)(frame + 0x2c) + y);

        if (mode <= 3) {
            uint32_t sway = Sar16(Math_Cosines[phase & 0x1ff] * (255u - (uint32_t)alpha));
            switch (mode) {
            case 0: VCALL(dst, 0x0c, src, x + sway, y, frame + 0x0c, 0u, arg8); break;
            case 1: VCALL(dst, 0x08, src, x + sway, y, frame + 0x0c, 0u, arg8); break;
            case 2: VCALL(dst, 0x20, src, x + sway, y, arg7, frame + 0x0c, 0u, arg8); break;
            case 3: VCALL(dst, 0x4c, src, x + sway, y, frame + 0x0c, 0u, arg8); break;
            }
        }

        uint32_t newTop = *(uint32_t *)(frame + 0x30) + 1;
        int32_t height = (int32_t)*(uint32_t *)(frame + 0x04);
        y += 1;
        phase += 8;
        *(uint32_t *)(frame + 0x30) = newTop;
        if ((int32_t)newTop >= height) break;
    }

    return 0;
}
