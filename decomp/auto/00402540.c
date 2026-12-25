#include "../decomp.h"

/* indexes a 16-bit table inside the object returned by GameFile_GetData */
GAME_FN(0x402540, CDECLCALL, uint16_t, Card_SortRank, (int index)) {
    uint32_t base = CALL(GameFile_GetData, (uint32_t *)0x5f2518);
    return *(uint16_t *)(base + index * 2);
}
