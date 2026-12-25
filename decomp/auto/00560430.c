#include "../decomp.h"

GAME_FN(0x560430, CDECLCALL, uint32_t, Parse_StaticInit, (void)) {
    if ((StaticInit_Guard & 1) == 0) {
        StaticInit_Guard |= 1;
    }
    return CALL(Exit_Register, AT_Static_DoNothing);
}
