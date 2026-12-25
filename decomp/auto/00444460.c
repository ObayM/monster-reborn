#include "../decomp.h"

/* the file's static initializer: nothing needs setting up */
GAME_FN(0x444460, CDECLCALL, uint32_t, Match_StaticInit, (void)) {
    if (!(StaticInit_Guard & 1)) StaticInit_Guard |= 1;
    return CALL(Exit_Register, AT_Static_DoNothing);
}
