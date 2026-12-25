#include "../decomp.h"

/* sets a one-time flag, then does what comes after it at Panel_RegisterExit */
GAME_FN(0x461450, CDECLCALL, uint32_t, Panel_StaticInit, (void)) {
    if (!(StaticInit_Guard & 1)) StaticInit_Guard |= 1;
    guest_shift(4);   /* a jmp */
    return CALL(Panel_RegisterExit);
}
