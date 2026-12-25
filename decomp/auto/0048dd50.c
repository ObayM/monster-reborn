#include "../decomp.h"

/* registers the chat's empty static initializer */
GAME_FN(0x48dd50, CDECLCALL, uint32_t, Chat_StaticInit, (void)) {
    if (!(StaticInit_Guard & 1)) {
        StaticInit_Guard |= 1;
    }
    return CALL(Exit_Register, AT_Static_DoNothing);
}
