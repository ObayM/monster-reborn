#include "../decomp.h"

/* classifies a character using the fast type table or GetStringTypeA, then masks the result */
GAME_FN(0x5c7b09, CDECLCALL, uint32_t, Char_GetTypeMask, (uint32_t ch, uint32_t mask)) {
    uint32_t base = GAME_VAR(uint32_t, 0x5f0fe8);

    if (ch + 1U <= 0x100U) {
        uint16_t typeWord = *(uint16_t *)(base + ch * 2U);
        return (uint32_t)typeWord & mask;
    }

    uint32_t leadIndex = (ch >> 8) & 0xffU;
    uint8_t leadByte = *(uint8_t *)(base + leadIndex * 2U + 1U);

    char buf[4];
    uint32_t len;

    if (leadByte & 0x80U) {
        buf[2] = 0;
        buf[0] = (char)((ch >> 8) & 0xffU);
        buf[1] = (char)(ch & 0xffU);
        len = 2;
    } else {
        buf[1] = 0;
        buf[0] = (char)(ch & 0xffU);
        len = 1;
    }

    uint16_t charType;
    uint32_t ok = CALL(GetStringTypeA_5cb181, 1, (uint32_t)buf, len, (uint32_t)&charType, 0, 0, 1);
    if (ok == 0) {
        return 0;
    }
    return (uint32_t)charType & mask;
}
