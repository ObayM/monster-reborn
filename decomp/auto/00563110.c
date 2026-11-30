#include "../decomp.h"

/* stores a value into two adjacent fields of an object */
GAME_FN(0x563110, THISCALL, void, sub_563110, (uint32_t *self, uint32_t value)) {
    self[0x68 / 4] = value; /* 0x68 */
    self[0x6c / 4] = value; /* 0x6c */
}
