#include "../decomp.h"

/* picks a value from the first byte of Region.dat (or 1 if unavailable) and passes it mod 6 to Language_Set */
GAME_FN(0x40f510, CDECLCALL, uint32_t, Region_Init, (void)) {
    uint32_t obj[12];
    uint32_t str[4]; /* [1]=ptr [2]=len [3]=cap */
    uint8_t val = 1;
    uint32_t len = 0;
    const char *src = (const char *)STR(0x5eb640, "Region.dat");
    uint32_t ret;
    uint8_t flag;

    CALL(GameFile_Construct, obj);
    while (src[len] != '\0') len++;

    str[1] = 0;
    str[2] = 0;
    str[3] = 0;
    if ((uint8_t)CALL(String_Reserve, str, len, 1) != 0) {
        char *d = (char *)str[1];
        uint32_t i;
        for (i = 0; i < len; i++) d[i] = src[i];
        str[2] = len;
        ((char *)str[1])[len] = 0;
    }

    ret = CALL(GameFile_LoadInSearchPaths, obj, str);
    flag = (ret == 0);

    if (str[1] != 0) {
        char *p = (char *)str[1];
        uint8_t c = (uint8_t)p[-1];
        if (c == 0 || c == 0xff) {
            CALL(Mem_Free, p - 1);
        } else {
            p[-1] = (char)(c - 1);
        }
    }
    str[1] = 0;
    str[2] = 0;
    str[3] = 0;

    if (flag) {
        uint8_t *p = (uint8_t *)CALL(GameFile_GetData, obj);
        Config_HasRegionFile = 1;
        val = (uint8_t)(*p >> 4);
    }
    CALL(Language_Set, (uint32_t)((uint32_t)val % 6));
    return CALL(GameFile_Destruct, obj);
}
