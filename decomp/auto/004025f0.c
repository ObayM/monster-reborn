#include "../decomp.h"

/* returns entry `id & 0x7ff` from the lazily-initialised CARD_Prop.bin table */
GAME_FN(0x4025f0, CDECLCALL, uint32_t, CardProp_Get_4025f0, (uint32_t id)) {
    if ((GAME_VAR(uint8_t, 0x5f24b0) & 1) == 0) {
        GAME_VAR(uint8_t, 0x5f24b0) = (uint8_t)(GAME_VAR(uint8_t, 0x5f24b0) | 1);
        CALL_THIS(0x402340, (uint32_t)0x5f2480, (uint32_t)0x5eb540);
        CALL_CDECL(0x5c387c, (uint32_t)0x402640);
    }
    uint32_t p = CALL_THIS(0x542220, (uint32_t)0x5f2480);
    return *(uint32_t *)(p + (id & 0x7ff) * 4);
}
