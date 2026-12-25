#include "../types/popup.h"

typedef struct { int32_t x, y; } Offset;

/* a shift by 16 that keeps the sign */
static uint32_t Sar16(uint32_t x) {
    return x & 0x80000000u ? x >> 16 | 0xffff0000u : x >> 16;
}

/* The window slides in from above while it opens and drops away while it closes: draws it at that offset. */
GAME_FN(0x4884c0, THISCALL, uint32_t, Dialog_DrawSliding, (Popup *self, uint32_t dst)) {
    Offset *offset = (Offset *)guest_frame();
    int32_t fade = self->fade;
    uint32_t y;

    offset->x = 0;

    if (fade <= 0) {
        uint32_t angle = (uint32_t)((int32_t)((uint32_t)fade + 0x100) / 2) - 0x80;
        y = Sar16((uint32_t)Math_Cosines[angle & 0x1ff] * 600) - 600;
    } else {
        uint32_t left = 0x100 - (uint32_t)fade;
        if ((int32_t)left < 0x80) {
            y = (uint32_t)((int32_t)((left * 3 - 0x180) * 5 * 5 * 8) / 128);
        } else {
            y = Sar16((0 - (uint32_t)Math_Cosines[(left * 2 + 0x80) & 0x1ff]) << 5);
        }
    }

    offset->y = y;

    return VCALL(self, 0x30, dst, self->x, self->y, offset);
}
