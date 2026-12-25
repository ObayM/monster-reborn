#include "../decomp.h"

/* returns entry `id & 0x7ff` from the lazily-initialised CARD_Prop.bin table */
GAME_FN(0x4025f0, CDECLCALL, uint32_t, CardProp_Get, (uint32_t id)) {
    if ((CardProp_FileMade & 1) == 0) {
        CardProp_FileMade = (uint8_t)(CardProp_FileMade | 1);
        CALL(DataFile_Init, (uint32_t)0x5f2480, (uint32_t)STR(0x5eb540, "Mege/bin#/CARD_Prop.bin"));
        CALL(Exit_Register, (uint32_t)AT_CardPropFile_Construct);
    }
    uint32_t p = CALL(GameFile_GetData, (uint32_t)0x5f2480);
    return *(uint32_t *)(p + (id & 0x7ff) * 4);
}
