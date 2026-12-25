#include "../decomp.h"

/* clears the field at offset 4 of the object */
GAME_FN(0x566320, THISCALL, void, KeyBindings_ClearDevices, (int self)) {
    *(uint32_t *)(self + 0x4) = 0;
}
