#include "../types/duel.h"

GAME_FN(0x589970, CDECLCALL, uint16_t, Run_FinalDestiny, (Effect *effect)) {
    if (effect->negated || Ask_RunStep != 0x80)
        return 0;
    CALL(Field_DestroyBy, effect, 0x7ff07ff);
    return 0x7f;
}
