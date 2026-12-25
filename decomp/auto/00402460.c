#include "../decomp.h"

/* the id of the card with this number (CARD_IntID.bin), from 2000 up its second picture */
GAME_FN(0x402460, CDECLCALL, uint32_t, Card_FromKind, (uint32_t param)) {
    uint32_t ret = 1;
    uint32_t p;
    uint32_t base;
    if ((CardIntId_FileMade & 1) == 0) {
        CardIntId_FileMade = CardIntId_FileMade | 1;
        CALL(DataFile_Init, 0x5f2410, (const char *)STR(0x5eb50c, "Mege/bin#/CARD_IntID.bin"));
        ret = CALL(Exit_Register, AT_CardIntIdFile_Destroy);
    }
    p = param & 0xffff;
    if (p >= 0xfa0) {
        return ret & 0xffff0000;
    }
    base = CALL(GameFile_GetData, 0x5f2410);
    return (uint32_t)*(uint16_t *)(base + (p % 2000) * 2) + (p >= 2000 ? 1u : 0u);
}
