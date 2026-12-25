#include "../decomp.h"

/* sets a one-time initialization flag and passes a callback to Exit_Register */
GAME_FN(0x491690, CDECLCALL, uint32_t, AcmReader_StaticInit, (void)) {
    uint8_t *flag = &StaticInit_Guard;
    if ((*flag & 1) == 0) {
        *flag = (uint8_t)(*flag | 1);
    }
    return CALL(Exit_Register, AT_Static_DoNothing);
}
