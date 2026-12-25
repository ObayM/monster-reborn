#include "../decomp.h"

/* tail-forwards to PcmReader_Open with ECX shifted back by the dword stored just before the object */
GAME_FN(0x492190, THISCALL, uint32_t, PcmReader_OpenThunk, (uint8_t *self, uint32_t arg)) {
    uint32_t adj = *(uint32_t *)(self - 4);
    return CALL(PcmReader_Open, (void *)(self - adj), arg);
}
