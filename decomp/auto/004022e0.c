#include "../types/duel.h"

/* which card it is (CARD_ID.bin), the same number for every picture of it */
GAME_FN(0x4022e0, CDECLCALL, uint16_t, Card_Kind, (uint32_t idx)) {
    if ((CardId_FileMade & 1) == 0) {
        CardId_FileMade |= 1;
        CALL(DataFile_Init, &CardId_File, (const char *)STR(0x5eb4f4, "Mege/bin#/CARD_ID.bin"));
        CALL(Exit_Register, AT_CardIdFile_Destroy);
    }
    if ((uint16_t)idx > KIND_NIMBLE_MOMONGA) {
        return 0xffff;
    }
    uint32_t table = CALL(GameFile_GetData, &CardId_File);
    return *(uint16_t *)(table + (idx & 0xffff) * 2);
}
