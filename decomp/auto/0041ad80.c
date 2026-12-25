#include "../decomp.h"

/* forwards a fill-rect call with self still in ECX */
GAME_FN(0x41ad80, THISCALL, uint32_t, Surface_FillRect_41ad80, (uint8_t *self, uint32_t param)) {
    return CALL(Surface_FillRect_4b1160, self, param);
}
