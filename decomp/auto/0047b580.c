#include "../decomp.h"

/* static initializer: allocates a 4-byte object with a vtable and sets up a circular list head at TextLayout_FactoryRef */
GAME_FN(0x47b580, CDECLCALL, void, TextLayoutFactory_ConstructRef, (void)) {
    uint32_t *factory = (uint32_t *)CALL(Mem_Alloc, 4);
    if (factory != NULL) {
        *factory = ADDR(TextLayoutFactory_Vtable);
    } else {
        factory = NULL;
    }
    TextLayout_Factory = (uint32_t)factory;
    TextLayout_FactoryRef = ADDR(TextFactoryRef_Vtable);
    /* next and prev of the shared ref point at itself for now */
    FIELD(uint32_t, &TextLayout_FactoryRef, 0xc) = ADDR(TextLayout_FactoryRef);
    FIELD(uint32_t, &TextLayout_FactoryRef, 0x8) = ADDR(TextLayout_FactoryRef);
}
