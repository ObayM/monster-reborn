#include "../types/surface.h"

GAME_FN(0x41ad00, THISCALL, uint32_t, Surface_HasFileName, (Surface *self)) {
    return self->file_name.length != 0;
}
