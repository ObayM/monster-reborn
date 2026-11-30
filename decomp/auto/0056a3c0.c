#include "../decomp.h"

/* returns true if the low 12 bits of a per-side, per-slot dword are zero */
GAME_FN(0x56a3c0, CDECLCALL, uint32_t, Slot_LowBitsZero_56a3c0, (uint32_t side, int32_t idx)) {
    uint32_t addr = 0xa55d74 + (side & 1) * 0x351 * 4 + (uint32_t)idx * 0x90;
    return (GAME_VAR(uint32_t, addr) & 0xfff) == 0;
}
