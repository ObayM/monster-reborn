#include "../decomp.h"

GAME_FN(0x487e40, CDECLCALL, uint32_t, PlaceMarks_StaticInit, (void)) {
    if (!(StaticInit_Guard & 1)) {
        StaticInit_Guard |= 1;
    }
    return CALL(Exit_Register, AT_Static_DoNothing);
}
