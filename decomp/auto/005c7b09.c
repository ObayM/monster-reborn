#include "../decomp.h"

/* classifies a character using the fast type table or GetStringTypeA, then masks the result */
GAME_FN(0x5c7b09, CDECLCALL, uint32_t, Char_GetTypeMask, (uint32_t ch, uint32_t mask)) {
    uint32_t table = Ctype_Table;

    /* single byte characters come straight out of the table */
    if (ch + 1U <= 0x100U) return *(uint16_t *)(table + ch * 2U) & mask;

    char bytes[4];
    int length;
    if (*(uint8_t *)(table + ((ch >> 8) & 0xffU) * 2U + 1U) & 0x80U) {   /* lead byte of a double byte character */
        bytes[2] = 0;
        bytes[0] = (char)((ch >> 8) & 0xffU);
        bytes[1] = (char)(ch & 0xffU);
        length = 2;
    } else {
        bytes[1] = 0;
        bytes[0] = (char)(ch & 0xffU);
        length = 1;
    }

    uint16_t type;
    if (!CALL(Crt_GetStringTypeA, 1, (uint32_t)bytes, length, (uint32_t)&type, 0, 0, 1)) return 0;
    return type & mask;
}
