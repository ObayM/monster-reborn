#include "../types/duel.h"

/* Soul Exchange: this turn the player may tribute one of the other player's monsters, but not attack */
GAME_FN(0x58e160, CDECLCALL, uint32_t, Run_SoulExchange, (Effect *effect)) {
    uint32_t spot = CALL(Effect_GetTarget, effect, 0);
    uint32_t player = spot & 0xff;
    uint32_t place = (spot >> 8) & 0xff;
    uint8_t *spill = (uint8_t *)guest_frame() + 0xc; /* the original spills the player over its stack argument */
    *(uint32_t *)spill = player;

    if (CALL(Effect_GetsPastBigShieldGardna, effect, player, place) == 0)
        return 0;

    uint32_t changed = CALL(Player_ChangeFlag, effect->player, PLAYER_FLAG_NO_BATTLE, 1);
    if (effect->negated)
        return changed & 0xffff0000u;

    if (CALL(Effect_TargetIsThere, effect, 0, 0) == 0)
        return 0;

    uint32_t from = effect->player;
    uint32_t link = LINK_MARK | from << 8;
    uint32_t r = CALL(Event_AddLink, from, effect->id, TABLE_SPOT(spill[0], place), link);
    return r & 0xffff0000u;
}
