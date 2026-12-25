#include "../decomp.h"

/* the C runtime's __init_monetary: puts the locale's money format into the lconv, or the default one back */
GAME_FN(0x5c8c69, CDECLCALL, uint32_t, InitMonetary_5c8c69, (void)) {
#define LCONV GAME_VAR(uint32_t *, 0x5f2100)
#define OLD GAME_VAR(uint32_t *, 0xa53a08)
    uint32_t *made = NULL, *to = (uint32_t *)0x5f20d0;
    if (GAME_VAR(uint32_t, 0xa539e0)) {
        made = (uint32_t *)CALL(calloc_5c50f2, 1, 0x30);
        if (!made) return 1;
        if (CALL(sub_5c8d34, made)) {
            CALL(Struct_FreeFields_5c8e8d, made);
            CALL(CrtFree_5c50aa, made);
            return 1;
        }
        to = made;
    }
    for (int i = 0; i < 3; i++) to[i] = LCONV[i];
    LCONV = to;
    CALL(Struct_FreeFields_5c8e8d, OLD);
    CALL(CrtFree_5c50aa, OLD);
    OLD = made;
    return 0;
}
