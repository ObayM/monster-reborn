#include "../decomp.h"

/* destroys the global factory reference, once, on the first run */
GAME_FN(0x47b790, CDECLCALL, void, TextLayoutFactory_DestructRef, (void)) {
    if (!(TextLayoutFactory_InitFlags & 1)) {
        TextLayoutFactory_InitFlags |= 1;
        CALL(SharedRef_DestructTextFactory, &TextLayout_FactoryRef);
    }
}
