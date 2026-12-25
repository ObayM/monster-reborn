#include "../types/surface.h"

/* forwards three byte-sized arguments packed into one dword to vtable slot 0x70 */
GAME_FN(0x41ac20, THISCALL, uint32_t, Surface_SetKeyBytes, (Surface *self, uint32_t arg1, uint32_t arg2, uint32_t arg3)) {
    uint32_t packed = (arg1 & 0xff) | ((arg2 & 0xff) << 8) | ((arg3 & 0xff) << 16);
    return VCALL(self, SURFACE_SET_KEY_COLOR, packed);
}
