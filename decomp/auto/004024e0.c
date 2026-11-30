#include "../decomp.h"

/* returns the 16-bit entry at the given index of the CARD_Pack.bin table (lazy-inits the static object on first use) */
GAME_FN(0x4024e0, CDECLCALL, uint32_t, CardPack_GetEntry_4024e0, (int32_t index)) {
    uint8_t flags = GAME_VAR(uint8_t, 0x5f2408);
    if ((flags & 1) == 0) {
        flags |= 1;
        GAME_VAR(uint8_t, 0x5f2408) = flags;
        CALL_THIS(0x402340, 0x5f23d8, 0x5eb528);
        CALL_CDECL(0x5c387c, 0x402530);
    }
    uint32_t p = CALL_THIS(0x542220, 0x5f23d8);
    return FIELD(uint16_t, p, index * 2);
}
