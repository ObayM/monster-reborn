#include "../types/duel_list.h"

/* where one of the five card slots sits on the window */
GAME_FN(0x43aba0, THISCALL, int32_t *, DuelList_GetSlotPos, (DuelList *self, int32_t *out, int32_t index)) {
    uint32_t names = self->pictures.list.names;
    uint8_t shown = self->scroll.shown;
    int32_t height = self->popup.height;
    int32_t slot_y = (int32_t)FIELD(uint32_t, (uint8_t *)names, 4 + shown * 8);

    int32_t sign = (height < 0) ? -1 : 0;
    uint32_t adjusted = (uint32_t)(height - sign);
    int32_t half = (int32_t)((adjusted >> 1) | (adjusted & 0x80000000u));

    int32_t y = slot_y - half + self->popup.y;
    int32_t x = (int32_t)((((uint32_t)index - 2u) << 6) + self->popup.x);

    out[0] = x;
    out[1] = y;
    return out;
}
