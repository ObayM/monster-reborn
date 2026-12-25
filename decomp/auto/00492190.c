#include "../decomp.h"

/* tail-forwards to PcmReader_Open with ECX shifted back by the dword stored just before the object */
GAME_FN(0x492190, THISCALL, uint32_t, PcmReader_OpenThunk, (uint8_t *self, uint32_t arg)) {
    return CALL(PcmReader_Open, self - *(uint32_t *)(self - 4), arg);
}
