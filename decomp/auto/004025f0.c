#include "../decomp.h"

/* returns entry `id & 0x7ff` from the lazily-initialised CARD_Prop.bin table */
GAME_FN(0x4025f0, CDECLCALL, uint32_t, CardProp_Get, (uint32_t id)) {
    if ((GAME_VAR(uint8_t, 0x5f24b0) & 1) == 0) {
        GAME_VAR(uint8_t, 0x5f24b0) = (uint8_t)(GAME_VAR(uint8_t, 0x5f24b0) | 1);
        CALL(DataFile_Init, (uint32_t)0x5f2480, (uint32_t)STR(0x5eb540, "Mege/bin#/CARD_Prop.bin"));
        CALL(sub_5c387c, (uint32_t)0x402640);
    }
    uint32_t p = CALL(Obj_GetPtr, (uint32_t)0x5f2480);
    return *(uint32_t *)(p + (id & 0x7ff) * 4);
}
