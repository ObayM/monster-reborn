#include "../decomp.h"

/* sets byte field at offset 0x68 on this object */
GAME_FN(0x4ac100, THISCALL, uint32_t, Surface_SetSystemMemory, (uint32_t self, uint8_t value)) {
    *(uint8_t *)(self + 0x68) = value;
    return 0;
}
