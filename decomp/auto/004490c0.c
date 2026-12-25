#include "../types/field_view.h"

/* advances the terrain fade by 8 and calls the picture list at the start and end of the fade */
GAME_FN(0x4490c0, THISCALL, uint32_t, TerrainFade_Update, (TerrainFade *self)) {
    uint32_t value;
    uint32_t newTime;

    if (self->time == 0 && self->terrain != 0) {
        uint32_t *pictureList = (uint32_t *)(uintptr_t)self->pictures;
        uint32_t *vtbl = (uint32_t *)pictureList[0];
        value = (uint32_t)self->terrain * 2u + 1u;
        CALL_THIS(vtbl[2], pictureList, value, 0xffffffffu);
    }

    newTime = (uint32_t)self->time + 8u;
    self->time = (int32_t)newTime;

    if ((int32_t)newTime >= 0x280) {
        uint32_t *pictureList = (uint32_t *)(uintptr_t)self->pictures;
        uint32_t *vtbl = (uint32_t *)pictureList[0];
        CALL_THIS(vtbl[3], pictureList, 1u);

        pictureList = (uint32_t *)(uintptr_t)self->pictures;
        vtbl = (uint32_t *)pictureList[0];
        value = (uint32_t)self->terrain * 2u + 1u;
        {
            uint32_t result = CALL_THIS(vtbl[3], pictureList, value);
            self->active = 0;
            return result;
        }
    }

    return newTime;
}
