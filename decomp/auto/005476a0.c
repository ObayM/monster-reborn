#include "../decomp.h"

/* zeroes five dwords of the object at offsets 0x00..0x10 */
GAME_FN(0x5476a0, THISCALL, void, Tween_Clear, (uint32_t *self)) {
    self[1] = 0;
    self[2] = 0;
    self[0] = 0;
    self[3] = 0;
    self[4] = 0;
}
