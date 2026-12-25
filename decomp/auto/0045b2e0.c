#include "../decomp.h"

/* Fills the whole surface (rect NULL) with color -1 on the object stored at this->0x08 */
GAME_FN(0x45b2e0, THISCALL, uint32_t, Surface_FillAll, (uint8_t *self, int32_t *rect)) {
    return CALL(Surface_FillRect_4975e0, *(uint8_t **)(self + 8), -1, rect);
}
