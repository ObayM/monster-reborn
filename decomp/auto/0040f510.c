#include "../decomp.h"

/* picks a value from the first byte of Region.dat (or 1 if unavailable) and passes it mod 6 to sub_5be140 */
GAME_FN(0x40f510, CDECLCALL, uint32_t, Region_Init_40f510, (void)) {
    uint32_t obj[12];
    uint32_t str[4]; /* [1]=ptr [2]=len [3]=cap */
    uint8_t val = 1;
    uint32_t len = 0;
    const char *src = (const char *)0x5eb640;
    uint32_t ret;
    uint8_t flag;

    CALL_THIS(0x540e20, obj);
    while (src[len] != '\0') len++;

    str[1] = 0;
    str[2] = 0;
    str[3] = 0;
    if ((uint8_t)CALL_THIS(0x402980, str, len, 1) != 0) {
        char *d = (char *)str[1];
        uint32_t i;
        for (i = 0; i < len; i++) d[i] = src[i];
        str[2] = len;
        ((char *)str[1])[len] = 0;
    }

    ret = CALL_THIS(0x543170, obj, str);
    flag = (ret == 0);

    if (str[1] != 0) {
        char *p = (char *)str[1];
        uint8_t c = (uint8_t)p[-1];
        if (c == 0 || c == 0xff) {
            CALL_CDECL(0x54a2d0, p - 1);
        } else {
            p[-1] = (char)(c - 1);
        }
    }
    str[1] = 0;
    str[2] = 0;
    str[3] = 0;

    if (flag) {
        uint8_t *p = (uint8_t *)CALL_THIS(0x542220, obj);
        GAME_VAR(uint8_t, 0x5f2fbd) = 1;
        val = (uint8_t)(*p >> 4);
    }
    CALL_CDECL(0x5be140, (uint32_t)((uint32_t)val % 6));
    return CALL_THIS(0x540e80, obj);
}
