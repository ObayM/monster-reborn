#include "../decomp.h"

/* one-time registration: marks the flag byte and registers a callback */
GAME_FN(0x55dcc0, CDECLCALL, uint32_t, Mutex_StaticInit2, (void)) {
    uint8_t *flag = &StaticInit_Guard;
    if ((*flag & 1) == 0) {
        *flag |= 1;
    }
    return CALL(Exit_Register, AT_Static_DoNothing);
}
