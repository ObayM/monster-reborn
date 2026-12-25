#include "../decomp.h"

/* clears or sets bit 7 of a per-index flag byte, returning 0x4000 if the bit was set before, 0x8000 if not */
GAME_FN(0x5cfd09, CDECLCALL, int32_t, File_SetModeFlag, (int32_t idx, int32_t mode)) {
    uint32_t *table = &Lowio_Blocks;
    uint8_t *flag = (uint8_t *)(table[idx >> 5] + 4 + (idx & 0x1f) * 0x24);
    uint8_t old = *flag;

    if (mode == 0x8000) {
        *flag = (uint8_t)(old & 0x7f);
    } else if (mode == 0x4000) {
        *flag = (uint8_t)(old | 0x80);
    } else {
        *(uint32_t *)CALL(Crt_GetErrnoPtr) = 0x16;
        return -1;
    }
    return (int32_t)(((0u - (uint32_t)((old & 0x80) != 0)) & 0xffffc000u) + 0x8000u);
}
