#include "../decomp.h"

/* the C runtime's __init_monetary: puts the locale's money format into the lconv, or the default one back */
GAME_FN(0x5c8c69, CDECLCALL, uint32_t, Locale_InitMonetary, (void)) {
#define LCONV GAME_VAR(uint32_t *, ADDR(Locale_Conventions))
#define OLD GAME_VAR(uint32_t *, ADDR(Locale_OldMonetaryPtr))
    uint32_t *made = NULL, *to = (uint32_t *)ADDR(Locale_MonetaryStrings);
    if (Locale_MonetaryDirty) {
        made = (uint32_t *)CALL(Crt_Calloc, 1, 0x30);
        if (!made) return 1;
        if (CALL(Locale_ReadMonetaryFields, made)) {
            CALL(Locale_FreeMonetaryStrings, made);
            CALL(Crt_Free, made);
            return 1;
        }
        to = made;
    }
    for (int i = 0; i < 3; i++) to[i] = LCONV[i];
    LCONV = to;
    CALL(Locale_FreeMonetaryStrings, OLD);
    CALL(Crt_Free, OLD);
    OLD = made;
    return 0;
}
