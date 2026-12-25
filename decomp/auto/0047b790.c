#include "../decomp.h"

/* one-time initializer for the global object at TextLayout_FactoryRef, guarded by bit 0 of TextLayoutFactory_InitFlags */
GAME_FN(0x47b790, CDECLCALL, void, TextLayoutFactory_DestructRef, (void)) {
    uint8_t v = TextLayoutFactory_InitFlags;
    if ((v & 1) == 0) {
        TextLayoutFactory_InitFlags = (uint8_t)(v | 1);
        CALL(SharedRef_DestructTextFactory, (void *)0x5f33d0);
    }
}
