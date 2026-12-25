#include "../types/affect_marks.h"

/* redraws the strips when the mode changed, then draws them over the surface, faded by the current phase */
GAME_FN(0x40e1f0, THISCALL, uint32_t, AffectMarks_Draw,
        (AffectMarks *self, Surface *surface, const uint32_t *pos, int32_t param))
{
    if (self->mode != (uint32_t)param) {
        self->mode = (uint32_t)param;
        CALL(AffectMarks_DrawStrips, self, param);
    }

    uint32_t idx = (self->phase - 0x80u) & 0x1ffu;
    int32_t shift = *(int32_t *)(ADDR(Math_Cosines) + idx * 4u);
    shift >>= 8;
    int32_t prod = (int32_t)((uint32_t)shift * 7u);
    if (prod < 0) {
        prod += 7;
    }
    prod >>= 3;

    return VCALL(surface, SURFACE_DRAW_ALIGNED, &self->strip, pos[0], pos[1], 0, (uint32_t)prod);
}
