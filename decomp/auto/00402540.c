#include "../decomp.h"

GAME_FN(0x402540, CDECLCALL, uint16_t, Card_SortRank, (int index)) {
    uint32_t table = CALL(GameFile_GetData, ADDR(CardSort_File));
    return *(uint16_t *)(table + index * 2);
}
