#include "../decomp.h"

/* static initializer: allocates a 4-byte object with a vtable and sets up a circular list head at TextLayout_FactoryRef */
GAME_FN(0x47b580, CDECLCALL, void, TextLayoutFactory_ConstructRef, (void)) {
    uint32_t *p = (uint32_t *)CALL(Mem_Alloc, 4);
    if (p != NULL) {
        *p = ADDR(TextLayoutFactory_Vtable);
    } else {
        p = NULL;
    }
    GAME_VAR(uint32_t *, ADDR(TextLayout_Factory)) = p;
    TextLayout_FactoryRef = ADDR(SharedRef_TextFactoryVtable);
    GAME_VAR(uint32_t, 0x5f33dc) = ADDR(TextLayout_FactoryRef);
    GAME_VAR(uint32_t, 0x5f33d8) = ADDR(TextLayout_FactoryRef);
}
