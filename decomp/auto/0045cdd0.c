#include "../decomp.h"

GAME_FN(0x45cdd0, CDECLCALL, uint32_t, CryptHeader_StaticInit, (void)) {
    uint8_t v = StaticInit_Guard;
    if ((v & 1) == 0) {
        StaticInit_Guard = v | 1;
    }
    return CALL(Exit_Register, AT_Static_DoNothing);
}
