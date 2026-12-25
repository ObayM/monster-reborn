#include "../decomp.h"

/* one 0x40-byte name per card id in the card data file */
GAME_FN(0x402290, CDECLCALL, uint32_t, Card_Name, (uint32_t id)) {
    uint32_t names = CALL(GameFile_GetData, (uint32_t *)ADDR(CardName_File));
    return names + (id & 0xffff) * 0x40;
}
