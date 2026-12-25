#include "../cards.h"

/* has the attack display show the outcome of the fight and the damage both sides took */
GAME_FN(0x407a20, CDECLCALL, void, Command_ShowBattleDamage, (void)) {
    uint32_t damage_player0 = Event_Arg3 & 0xffu;
    uint32_t damage_player1 = Event_Arg3 >> 8u;
    uint32_t left = GAME_VAR(uint32_t, 0xa57850);
    uint32_t right = GAME_VAR(uint32_t, 0xa57860);
    if ((GAME_VAR(uint8_t, ADDR(Command_State)) & 0x7f) == 0) {
        CALL(Battle_CalcResult, 0);
        CALL(AttackDisplay_ShowResult, left, right, damage_player0, damage_player1);
        /* bump the 7-bit step counter */
        uint32_t state = Command_State;
        Command_State = state ^ (((state + 1) ^ state) & 0x7f);
    }
    if (CALL(AttackDisplay_IsPlaying) == 0) {
        END_COMMAND();
    }
}
