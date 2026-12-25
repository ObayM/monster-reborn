#include "../decomp.h"

/* forwards three byte-sized arguments packed into one dword to virtual method slot 0x70 */
GAME_FN(0x41ac20, THISCALL, uint32_t, Surface_SetKeyBytes, (uint32_t *self, uint32_t arg1, uint32_t arg2, uint32_t arg3)) {
    uint32_t *vtbl = *(uint32_t **)self;
    uint32_t packed = ((arg3 & 0xff) << 16) | ((arg2 & 0xff) << 8) | (arg1 & 0xff);
    return CALL_THIS(vtbl[0x70 / 4], self, packed);
}
