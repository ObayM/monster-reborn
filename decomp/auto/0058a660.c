#include "../types/duel.h"

/* Solomon's Lawbook keeps a flag on its owner's player set for as long as it counts;
 * a negated effect leaves everything alone. */
GAME_FN(0x58a660, CDECLCALL, uint32_t, Run_SolomonsLawbook, (Effect *effect))
{
    if (effect->negated)
        return (uint32_t)(uintptr_t)effect & 0xffff0000u;

    return CALL(Player_ChangeFlag, effect->player, PLAYER_FLAG_SKIP_STANDBY, 1) & 0xffff0000u;
}
