#include "../decomp.h"

/* one-time initializer that registers the callback at Static_DoNothing */
GAME_FN(0x45ce00, CDECLCALL, uint32_t, CryptHeader_StaticInit2, (void)) {
    uint8_t cl = StaticInit_Guard;
    if ((cl & 1) == 0) {
        StaticInit_Guard = (uint8_t)(cl | 1);
    }
    return CALL(Exit_Register, AT_Static_DoNothing);
}
