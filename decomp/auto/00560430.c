#include "../decomp.h"

GAME_FN(0x560430, CDECLCALL, uint32_t, Parse_StaticInit, (void)) {
    uint8_t *flag = &StaticInit_Guard;
    if ((*flag & 1) == 0) {
        *flag = (uint8_t)(*flag | 1);
    }
    return CALL(Exit_Register, AT_Static_DoNothing);
}
