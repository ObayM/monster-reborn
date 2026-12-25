#include "../decomp.h"

/* sets the object's vtable pointer to 0x5dc034 */
GAME_FN(0x492630, THISCALL, void, sub_492630, (uint32_t *self)) {
    self[0] = STR(0x5dc034, "$<\\");
}
