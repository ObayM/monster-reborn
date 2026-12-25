#include "../decomp.h"

/* which card it is (CARD_ID.bin), the same number for every picture of it */
GAME_FN(0x4022e0, CDECLCALL, uint16_t, Card_Kind, (uint32_t idx)) {
    if ((GAME_VAR(uint8_t, 0x5f2478) & 1) == 0) {
        GAME_VAR(uint8_t, 0x5f2478) = GAME_VAR(uint8_t, 0x5f2478) | 1;
        CALL(DataFile_Init, 0x5f2448, (const char *)STR(0x5eb4f4, "Mege/bin#/CARD_ID.bin"));
        CALL(sub_5c387c, 0x402450);
    }
    if ((uint16_t)idx > 0x45b) {
        return 0xffff;
    }
    {
        uint32_t p = CALL(Obj_GetPtr, 0x5f2448);
        uint16_t v = *(uint16_t *)(p + (idx & 0xffff) * 2);
        return v;
    }
}
