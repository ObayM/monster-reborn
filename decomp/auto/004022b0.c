#include "../decomp.h"

GAME_FN(0x4022b0, CDECLCALL, uint32_t, Card_Text, (uint32_t idx)) {
    uint32_t base = CALL(GameFile_GetData, 0x5f2578);
    uint32_t off = idx & 0xffff;
    uint32_t other = CALL(GameFile_GetData, 0x5f2548);
    return other + FIELD(uint32_t, base, off * 4);
}
