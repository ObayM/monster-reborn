#include "../decomp.h"

/* reads a byte field at offset 8 of the object */
GAME_FN(0x55dcb0, THISCALL, uint8_t, SingleInstance_IsRunning, (void *self)) {
    return *(uint8_t *)((char *)self + 8);
}
