#include "../decomp.h"

/* set the byte field at offset 0x58 of the object */
GAME_FN(0x496c80, THISCALL, void, Object_SetByte58_496c80, (uint8_t *self, uint8_t value)) {
    *(uint8_t *)((char *)self + 0x58) = value;
}
