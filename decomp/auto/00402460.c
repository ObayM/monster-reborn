#include "../decomp.h"

/* the id of the card with this number (CARD_IntID.bin), from 2000 up its second picture */
GAME_FN(0x402460, CDECLCALL, uint32_t, Card_FromKind, (uint32_t kind)) {
    uint32_t atexit_result = 1;
    if ((CardIntId_FileMade & 1) == 0) {
        CardIntId_FileMade |= 1;
        CALL(DataFile_Init, &CardIntId_File, (const char *)STR(0x5eb50c, "Mege/bin#/CARD_IntID.bin"));
        atexit_result = CALL(Exit_Register, AT_CardIntIdFile_Destroy);
    }
    kind &= 0xffff;
    if (kind >= 4000) {
        return atexit_result & 0xffff0000;
    }
    uint32_t table = CALL(GameFile_GetData, &CardIntId_File);
    return *(uint16_t *)(table + (kind % 2000) * 2) + (kind >= 2000);
}
