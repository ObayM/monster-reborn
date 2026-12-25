#include "../decomp.h"

GAME_FN(0x589970, CDECLCALL, uint16_t, Run_FinalDestiny, (uint8_t *p1)) {
    if ((p1[4] & 4) != 0)
        return 0;
    if (GAME_VAR(uint8_t, Ask_RunStep) != 0x80)
        return 0;
    CALL(Field_DestroyBy, (uint16_t *)p1, 0x7ff07ff);
    return 0x7f;
}
