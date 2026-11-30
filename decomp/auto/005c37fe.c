#include "../decomp.h"

/* appends a value to a global dynamic pointer array (begin 0xa5970c, end 0xa59708), growing it by 0x10 bytes when full; returns the value or 0 on failure */
GAME_FN(0x5c37fe, CDECLCALL, uint32_t, sub_5c37fe_5c37fe, (uint32_t value)) {
    uint32_t ret;
    uint32_t cur;
    uint32_t size;

    CALL_CDECL(0x5c70f8);
    size = CALL_CDECL(0x5c725c, GAME_VAR(uint32_t, 0xa5970c));
    cur = GAME_VAR(uint32_t, 0xa59708);
    if (size < cur - GAME_VAR(uint32_t, 0xa5970c) + 4) {
        uint32_t sz2 = CALL_CDECL(0x5c725c, GAME_VAR(uint32_t, 0xa5970c));
        uint32_t np = CALL_CDECL(0x5c7124, GAME_VAR(uint32_t, 0xa5970c), sz2 + 0x10);
        if (np == 0) {
            ret = 0;
            CALL_CDECL(0x5c7101);
            return ret;
        }
        int32_t diff = (int32_t)(GAME_VAR(uint32_t, 0xa59708) - GAME_VAR(uint32_t, 0xa5970c));
        GAME_VAR(uint32_t, 0xa5970c) = np;
        cur = np + (uint32_t)(diff >> 2) * 4;
        GAME_VAR(uint32_t, 0xa59708) = cur;
    }
    *(uint32_t *)cur = value;
    GAME_VAR(uint32_t, 0xa59708) += 4;
    ret = value;
    CALL_CDECL(0x5c7101);
    return ret;
}
