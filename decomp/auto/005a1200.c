#include "../decomp.h"

GAME_FN(0x5a1200, CDECLCALL, uint32_t, BattleStep_Start, (int32_t param_1)) {
    uint32_t flag = param_1 != 0 ? 0xFFFFFFFFu : 0;
    flag &= 0x8000;
    CALL(Event_Post, flag | 0x32, 1, 0, 0);
    CALL(Event_Post, flag | 0x53, 0, 0, 0);
    return 1;
}
