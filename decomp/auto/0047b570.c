#include "../decomp.h"

/* runs two subsystem init/update steps in order */
GAME_FN(0x47b570, CDECLCALL, uint32_t, TextLayoutFactory_StaticInit, (void)) {
    CALL(TextLayoutFactory_ConstructRef, );
    return CALL(TextLayoutFactory_RegisterExit, );
}
