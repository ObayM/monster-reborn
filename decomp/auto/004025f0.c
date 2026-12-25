#include "../decomp.h"

/* returns entry `kind & 0x7ff` from the lazily-initialised CARD_Prop.bin table */
GAME_FN(0x4025f0, CDECLCALL, uint32_t, CardProp_Get, (uint32_t kind)) {
    if ((CardProp_FileMade & 1) == 0) {
        CardProp_FileMade |= 1;
        CALL(DataFile_Init, ADDR(CardProp_File), (uint32_t)STR(0x5eb540, "Mege/bin#/CARD_Prop.bin"));
        CALL(Exit_Register, (uint32_t)AT_CardPropFile_Construct);
    }
    uint32_t props = CALL(GameFile_GetData, ADDR(CardProp_File));
    return *(uint32_t *)(props + (kind & 0x7ff) * 4);
}
