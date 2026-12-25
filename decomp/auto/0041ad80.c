#include "../types/surface.h"

/* forwards a fill-rect call with self still in ECX */
GAME_FN(0x41ad80, THISCALL, uint32_t, Surface_FillRectThunk, (Surface *self, uint32_t param)) {
    return CALL(Surface_FillRect, self, param);
}
