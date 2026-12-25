#include "../decomp.h"

/* the 16-bit entry with this index from CARD_Pack.bin, whose file object is loaded on first use */
GAME_FN(0x4024e0, CDECLCALL, uint32_t, CardPack_GetEntry, (int32_t index)) {
    if ((CardPack_FileMade & 1) == 0) {
        CardPack_FileMade |= 1;
        CALL(DataFile_Init, &CardPack_File, STR(0x5eb528, "Mege/bin#/CARD_Pack.bin"));
        CALL(Exit_Register, AT_CardPackFile_Destroy);
    }
    uint32_t table = CALL(GameFile_GetData, &CardPack_File);
    return *(uint16_t *)(table + index * 2);
}
