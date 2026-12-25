#include "../cards.h"

GAME_FN(0x5897b0, CDECLCALL, uint16_t, Run_Waboku, (Effect *effect)) {
    if (!effect->negated)
        CALL(Player_ChangeFlag, effect->player, 0x16, 1);
    return 0;
}
