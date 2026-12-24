#include "../decomp.h"

/* tail-forwards to 0x4921a0 with ECX shifted back by the dword stored just before the object */
GAME_FN(0x492190, THISCALL, uint32_t, sub_492190, (uint8_t *self, uint32_t arg)) {
    uint32_t adj = *(uint32_t *)(self - 4);
    return CALL_THIS(0x4921a0, (void *)(self - adj), arg);
}
