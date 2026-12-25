#include "../decomp.h"

/* draws a widget: clears/updates sub-object, then draws a clipped rect with a pulsing offset */
GAME_FN(0x44ed60, THISCALL, void, TextInput_Draw, (uint32_t *self, uint32_t *obj)) {
    int32_t rect[4];
    uint32_t saved;
    int32_t base;
    CALL(TextKeys_Update, (uint32_t)self + 0x11c);
    CALL_THIS(((uint32_t *)*obj)[0x4c / 4], obj, (uint32_t)self + 0x40, self[0], self[1], 0, 0, self);
    if (*(uint8_t *)((uint8_t *)self + 0x14) != 0) {
        base = ((int32_t *)self[0x34 / 4 * 0 + 0xd])[self[10]];
        if ((int32_t)self[0xb] < 0x80) {
            rect[0] = base + (int32_t)self[0];
            rect[2] = rect[0] + 1;
            rect[1] = (int32_t)self[1];
            rect[3] = (int32_t)self[3] - 1;
            saved = CALL(Surface_GetFillColor, obj);
            CALL(Surface_SetFillColor, obj, self[4]);
            CALL_THIS(((uint32_t *)*obj)[0x44 / 4], obj, rect);
            CALL(Surface_SetFillColor, obj, saved);
        }
        self[0xb] = (self[0xb] + 8) & 0xff;
    }
}
