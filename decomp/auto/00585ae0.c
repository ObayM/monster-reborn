#include "../types/duel.h"

/* Returns the card named by the effect's serial number from the graveyard to the top of the deck */
GAME_FN(0x585ae0, CDECLCALL, uint32_t, Run_WingedSageFalcos, (Effect *effect)) {
    return CALL(Grave_ToDeck, effect->player, effect->serial, 1) & 0xffff0000u;
}
