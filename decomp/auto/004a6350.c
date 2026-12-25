#include "../decomp.h"

/* calls an initializer then tail-calls another routine, forwarding its result */
GAME_FN(0x4a6350, CDECLCALL, uint32_t, DirectInput_StaticInitHolder, (void)) {
    CALL(DirectInput_ConstructHolder);
    return CALL(DirectInput_RegisterHolderExit);
}
