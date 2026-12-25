#include "../decomp.h"

GAME_FN(0x402290, CDECLCALL, uint32_t, Card_Name, (uint32_t id)) {
    uint32_t base = CALL(GameFile_GetData, (uint32_t *)0x5f25a8);
    return base + ((id & 0xffff) * 0x40);
}
