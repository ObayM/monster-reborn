#include "../decomp.h"

/* the C runtime's __init_monetary: puts the locale's money format into the lconv, or the default one back */
#define LCONV GAME_VAR(uint32_t *, ADDR(Locale_Conventions))
#define OLD GAME_VAR(uint32_t *, ADDR(Locale_OldMonetaryPtr))

GAME_FN(0x5c8c69, CDECLCALL, uint32_t, Locale_InitMonetary, (void)) {
    uint32_t *fresh = NULL;
    uint32_t *fields = (uint32_t *)ADDR(Locale_MonetaryStrings);   /* the built-in default */

    if (Locale_MonetaryDirty) {
        fresh = (uint32_t *)CALL(Crt_Calloc, 1, 0x30);
        if (!fresh) return 1;
        if (CALL(Locale_ReadMonetaryFields, fresh)) {
            CALL(Locale_FreeMonetaryStrings, fresh);
            CALL(Crt_Free, fresh);
            return 1;
        }
        fields = fresh;
    }
    for (int i = 0; i < 3; i++) fields[i] = LCONV[i];
    LCONV = fields;
    CALL(Locale_FreeMonetaryStrings, OLD);
    CALL(Crt_Free, OLD);
    OLD = fresh;
    return 0;
}
