#include "../decomp.h"

/* writes two fields of the object into caller-supplied output pointers and returns 0 */
GAME_FN(0x54b160, THISCALL, uint32_t, MouseState_GetPos, (void *self, uint32_t *out1, uint32_t *out2)) {
    *out1 = FIELD(uint32_t, self, 0x14);
    *out2 = FIELD(uint32_t, self, 0x18);
    return 0;
}
