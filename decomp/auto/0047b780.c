#include "../decomp.h"

/* registers the function at TextLayoutFactory_DestructRef with some game subsystem */
GAME_FN(0x47b780, CDECLCALL, uint32_t, TextLayoutFactory_RegisterExit, (void)) {
    return CALL(Exit_Register, AT_TextLayoutFactory_DestructRef);
}
