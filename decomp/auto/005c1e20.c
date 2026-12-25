#include "../decomp.h"

/* calls an initializer/registration routine with a static data object */
GAME_FN(0x5c1e20, CDECLCALL, uint32_t, Crt_RegisterStaticObject, (void)) {
    return CALL(Exit_Register, 0x5c1e2c);
}
