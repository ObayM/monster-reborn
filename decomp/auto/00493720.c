#include "../decomp.h"

/* sets a one-time initialization flag and registers a callback */
GAME_FN(0x493720, CDECLCALL, uint32_t, WinApp_StaticInit4, (void)) {
    uint8_t *flag = &StaticInit_Guard;
    if ((*flag & 1) == 0) {
        *flag |= 1;
    }
    return CALL(Exit_Register, AT_Static_DoNothing);
}
