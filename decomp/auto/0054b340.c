#include "../decomp.h"

/* same guard pattern as Mouse_StaticInit1 */
GAME_FN(0x54b340, CDECLCALL, uint32_t, Mouse_StaticInit2, (void)) {
    if ((StaticInit_Guard & 1) == 0) {
        StaticInit_Guard |= 1;
    }
    return CALL(Exit_Register, AT_Static_DoNothing);
}
