#include "../types/duel.h"

GAME_FN(0x592b00, CDECLCALL, uint32_t, Ask_ConfirmTarget,
        (Effect *effect, uint32_t player, uint32_t place)) {
    if (!IS_COMPUTER(effect->player) && !CALL(Pick_IsConfirmed))
        return 0;
    CALL(Effect_AddTarget, effect, player, place);
    return 1;
}
