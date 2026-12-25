#include "../cards.h"

/* Gravekeeper's Servant and Archfiend Interceptor, once per attack */
GAME_FN(0x5a1e50, CDECLCALL, uint32_t, BattleStep_AttackCosts, (uint32_t player))
{
    uint32_t side = GAME_VAR(uint32_t, Battle_State) >> 1 & 1;
    if (GAME_VAR(uint8_t, Battle_State) & 0x10) return 1;
    GAME_VAR(uint16_t, Battle_State) |= 0x10;
    if (CALL(Monster_IgnoresSpells, player, GAME_VAR(uint32_t, Battle_State) >> 8 & 7)) return 1;
    int n = CALL(Field_CountActive, side, 0x427);
    if (n > 0) {
        send_message(side ? 0x801e : 0x1e, 0x427, 0, 0);
        CALL(Deck_DiscardTop, player, n, 1);
    }
    n = CALL(Field_CountActiveBoth, 0x42a);
    if (n > 0) {
        send_message(player ? 0x801e : 0x1e, 0x42a, 1, 0);
        CALL(Player_PayLife, player, n * 500);
    }
    return 1;
}
