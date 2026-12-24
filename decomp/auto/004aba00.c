#include "../decomp.h"

/* allocates a surface's pixel buffer for the given width, height and format and marks it ready */
GAME_FN(0x4aba00, THISCALL, uint32_t, Surface_Create_4aba00,
        (uint8_t *self, int32_t width, int32_t height, int32_t format))
{
    uint8_t *frame = (uint8_t *)guest_frame();
    uint32_t *rect = (uint32_t *)(frame + 0x0c);
    uint32_t buf = 0;
    uint32_t pitch = 0;
    int i;

    FIELD(int32_t, self, 0x3c) = width;
    FIELD(int32_t, self, 0x40) = height;
    CALL_STD(GAME_VAR(uint32_t, 0x5da2ac), rect, 0, 0, width, height);

    switch (format) {
    case 4:
        if (FIELD(uint8_t, self, 0x7d) == 0) {
            buf = CALL_CDECL(0x54a1d0,
                (uint32_t)FIELD(int32_t, self, 0x40) *
                (uint32_t)FIELD(int32_t, self, 0x3c) * 2u);
            pitch = (uint32_t)FIELD(int32_t, self, 0x3c) << 1;
        } else {
            uint32_t hdc;
            uint32_t dc;
            uint32_t w;

            for (i = 0; i < 11; i++) {
                *((uint32_t *)(frame + 0x1c) + i) = 0;
            }
            w = (uint32_t)FIELD(int32_t, self, 0x3c);
            *((uint32_t *)(frame + 0x1c)) = 0x28;
            *((uint32_t *)(frame + 0x20)) = w;
            *((uint16_t *)(frame + 0x28)) = 1;
            *((uint32_t *)(frame + 0x24)) = 0u - w;
            *((uint16_t *)(frame + 0x2a)) = 0x10;
            *((uint32_t *)(frame + 0x2c)) = 0;

            hdc = CALL_STD(GAME_VAR(uint32_t, 0x5da274), 0);
            FIELD(uint32_t, self, 0x34) =
                CALL_STD(GAME_VAR(uint32_t, 0x5da040),
                         hdc, (uint32_t *)(frame + 0x1c), 0,
                         (uint32_t *)(frame + 0x4c), 0, 0);
            CALL_STD(GAME_VAR(uint32_t, 0x5da270), 0, hdc);
            if (FIELD(uint32_t, self, 0x34) == 0) {
                return 1;
            }
            dc = CALL_STD(GAME_VAR(uint32_t, 0x5da044), 0);
            FIELD(uint32_t, self, 0x38) = dc;
            CALL_STD(GAME_VAR(uint32_t, 0x5da048), dc,
                     FIELD(uint32_t, self, 0x34));
            pitch = (uint32_t)FIELD(int32_t, self, 0x3c) << 1;
            buf = *((uint32_t *)(frame + 0x4c));
        }
        break;

    case 10:
    case 11:
    case 12:
    case 13:
        buf = CALL_CDECL(0x54a1d0,
            (uint32_t)FIELD(int32_t, self, 0x40) *
            (uint32_t)FIELD(int32_t, self, 0x3c) * 4u);
        pitch = (uint32_t)FIELD(int32_t, self, 0x3c) << 2;
        break;

    default:
        return 1;
    }

    FIELD(uint32_t, self, 0x10) = buf;
    FIELD(uint32_t, self, 0x14) = pitch;
    FIELD(uint32_t, self, 0x18) = rect[0];
    FIELD(uint32_t, self, 0x1c) = rect[1];
    FIELD(uint32_t, self, 0x20) = rect[2];
    FIELD(uint32_t, self, 0x24) = rect[3];

    FIELD(uint8_t, self, 0x0c) = 1;
    FIELD(uint32_t, self, 0x2c) = 0;
    FIELD(uint8_t, self, 0x78) = (format >= 10) ? 1 : 0;
    FIELD(int32_t, self, 0x74) = format;
    FIELD(uint32_t, self, 0x2c) = (uint32_t)format;
    FIELD(uint8_t, self, 0x7b) = 1;
    CALL_THIS(0x4b1160, self, 0);
    return 0;
}
