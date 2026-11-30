#include "../decomp.h"

/* looks up a 16-bit card ID in the CARD_IntID.bin table (index mod 2000, +1 if id >= 2000); returns 0 if id >= 4000 */
GAME_FN(0x402460, CDECLCALL, uint32_t, Card_GetIntID_402460, (uint32_t param)) {
    uint32_t ret = 1;
    uint32_t p;
    uint32_t base;
    if ((GAME_VAR(uint8_t, 0x5f2440) & 1) == 0) {
        GAME_VAR(uint8_t, 0x5f2440) = GAME_VAR(uint8_t, 0x5f2440) | 1;
        CALL_THIS(0x402340, 0x5f2410, (const char *)0x5eb50c);
        ret = CALL_CDECL(0x5c387c, 0x4024d0);
    }
    p = param & 0xffff;
    if (p >= 0xfa0) {
        return ret & 0xffff0000;
    }
    base = CALL_THIS(0x542220, 0x5f2410);
    return (uint32_t)*(uint16_t *)(base + (p % 2000) * 2) + (p >= 2000 ? 1u : 0u);
}
