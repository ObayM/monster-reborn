#include "../decomp.h"

GAME_FN(0x56a3c0, CDECLCALL, uint32_t, Place_IsEmpty, (uint32_t side, int32_t idx)) {
    uint32_t addr = ADDR(Place_Card) + (side & 1) * 0x351 * 4 + (uint32_t)idx * 0x90;
    return (GAME_VAR(uint32_t, addr) & 0xfff) == 0;
}
