#include "../cards.h"

/* Gravekeeper's Servant and Archfiend Interceptor, once per attack */
GAME_FN(0x5a1e50, CDECLCALL, uint32_t, BattleStep_AttackCosts, (uint32_t player))
{
    uint32_t side = Battle_State >> 1 & 1;
    if (GAME_VAR(uint8_t, ADDR(Battle_State)) & 0x10) return 1;
    GAME_VAR(uint16_t, ADDR(Battle_State)) |= 0x10;
    if (CALL(Monster_IgnoresSpells, player, Battle_State >> 8 & 7)) return 1;
    int32_t count = CALL(Field_CountActive, side, KIND_GRAVEKEEPERS_SERVANT);
    if (count > 0) {
        send_message(EVENT_OF(side, EVENT_SHOW_WORKING), KIND_GRAVEKEEPERS_SERVANT, 0, 0);
        CALL(Deck_DiscardTop, player, count, 1);
    }
    count = CALL(Field_CountActiveBoth, KIND_ARCHFIEND_INTERCEPTOR);
    if (count > 0) {
        send_message(EVENT_OF(player, EVENT_SHOW_WORKING), KIND_ARCHFIEND_INTERCEPTOR, 1, 0);
        CALL(Player_PayLife, player, count * 500);
    }
    return 1;
}
