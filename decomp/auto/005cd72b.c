#include "../decomp.h"

/* Looks up bit 0x40 in the 0x24-byte entry for a handle, 32 handles per block */
GAME_FN(0x5cd72b, CDECLCALL, uint32_t, CRT_FdIsDevice, (uint32_t handle)) {
    if (handle >= Lowio_HandleCount)
        return 0;

    uint32_t slot = (uint32_t)((int32_t)handle >> 5);
    uint32_t *table = &Lowio_Blocks;
    uint8_t *entry = (uint8_t *)(uintptr_t)table[slot];
    return (uint32_t)(entry[4 + (handle & 0x1f) * 0x24] & 0x40);
}
