#include "../decomp.h"

/* initializes three fields: -1, 0, -1 */
GAME_FN(0x465c20, THISCALL, void, CardEntry_Construct, (uint32_t *self)) {
    self[0] = 0xffffffff;
    self[1] = 0;
    self[2] = 0xffffffff;
}
