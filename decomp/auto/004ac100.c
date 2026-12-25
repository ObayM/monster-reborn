#include "../types/surface.h"

/* chooses whether the surface lives in system memory */
GAME_FN(0x4ac100, THISCALL, uint32_t, Surface_SetSystemMemory, (Surface *self, uint8_t value)) {
    self->system_memory = value;
    return 0;
}
