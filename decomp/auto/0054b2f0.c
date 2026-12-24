#include "../decomp.h"

/* clears two pairs of flag bytes on the object */
GAME_FN(0x54b2f0, THISCALL, void, sub_54b2f0, (uint8_t *self)) {
    uint8_t al = 0;
    self[0xc] = al;
    self[0x6] = al;
    self[0xd] = al;
    self[0x7] = al;
}
