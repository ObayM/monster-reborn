#include "../decomp.h"

/* sets a one-time flag and registers the handler at Static_DoNothing */
GAME_FN(0x486260, CDECLCALL, uint32_t, SharedRef_StaticInit, (void)) {
    uint8_t *p = &StaticInit_Guard;
    if ((*p & 1) == 0) {
        *p |= 1;
    }
    return CALL(Exit_Register, AT_Static_DoNothing);
}
