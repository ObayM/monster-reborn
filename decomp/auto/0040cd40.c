#include "../decomp.h"

/* registers a callback once, guarding with a global flag byte */
GAME_FN(0x40cd40, CDECLCALL, uint32_t, CardAnim_StaticInit, (void)) {
    uint8_t *flag = &StaticInit_Guard;
    if ((*flag & 1) == 0) {
        *flag |= 1;
    }
    return CALL(Exit_Register, AT_Static_DoNothing);
}
