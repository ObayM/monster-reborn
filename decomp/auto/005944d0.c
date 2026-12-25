#include "../types/duel.h"

/* the computer tries the opponent's side first */
GAME_FN(0x5944d0, CDECLCALL, uint64_t, Ask_MonsterEitherSide, (Effect *effect, uint32_t arg)) {
    if (IS_COMPUTER(effect->player))
        return CALL64(Cpu_AskTarget, effect, arg, 500);
    return CALL64(Ask_PickTarget, effect, arg);
}
