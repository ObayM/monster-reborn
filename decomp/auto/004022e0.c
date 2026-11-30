#include "../decomp.h"

/* Look up a card ID by index from Mege/bin#/CARD_ID.bin; returns 0xffff when out of range */
GAME_FN(0x4022e0, CDECLCALL, uint32_t, Card_GetId_4022e0, (uint32_t idx)) {
    if ((GAME_VAR(uint8_t, 0x5f2478) & 1) == 0) {
        GAME_VAR(uint8_t, 0x5f2478) = GAME_VAR(uint8_t, 0x5f2478) | 1;
        CALL_THIS(0x402340, 0x5f2448, (const char *)0x5eb4f4);
        CALL_CDECL(0x5c387c, 0x402450);
    }
    if ((uint16_t)idx > 0x45b) {
        return 0xffff;
    }
    {
        uint32_t p = CALL_THIS(0x542220, 0x5f2448);
        uint16_t v = *(uint16_t *)(p + (idx & 0xffff) * 2);
        return (p & 0xffff0000u) | v;
    }
}
