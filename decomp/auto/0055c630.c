#include "../decomp.h"

/* sets a field at offset 0x14 of the object to 5 */
GAME_FN(0x55c630, THISCALL, void, Obj_SetField14_55c630, (uint8_t *self)) {
    FIELD(uint32_t, self, 0x14) = 5;
}
