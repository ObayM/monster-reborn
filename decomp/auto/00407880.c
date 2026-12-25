#include "../cards.h"

/* puts attacker, target and their players on the attack display, then waits until it is done */
GAME_FN(0x407880, CDECLCALL, uint32_t, Command_DeclareAttack, (void)) {
    uint32_t player = (Event_Current & 0xffffu) >> 15;
    uint32_t attacker_place = Event_Arg1;
    uint32_t target_place = Event_Arg2 & 0xffffu;
    uint32_t target_player = Event_Arg3;

    if ((GAME_VAR(uint8_t, ADDR(Command_State)) & 0x7f) == 0) {
        GAME_VAR(uint16_t, ADDR(Battle_State)) &= 0xfffb;
        uint32_t flip = (GAME_VAR(uint8_t, ADDR(Battle_State)) ^ player) & 1u;
        GAME_VAR(uint16_t, ADDR(Battle_State)) ^= (uint16_t)flip;

        /* bit 1: who is attacked, 8 to 10: the attacker's place, 11 to 13: the target's */
        uint32_t side = (target_player != 0 ? target_player - 1u : 1u - player) & 1u;
        uint32_t bits = ((target_place & 7u) << 3) | (attacker_place & 7u);
        bits = (bits << 7) | side;
        bits = (bits << 1) | (Battle_State & 0xc0fdu);
        GAME_VAR(uint16_t, ADDR(Battle_State)) = (uint16_t)bits;

        CALL(AttackDisplay_SetAttacker, attacker_place);
        CALL(AttackDisplay_SetTarget, target_player - 1u, target_place);

        /* bump the 7-bit step counter */
        uint32_t state = Command_State;
        Command_State = state ^ (((state + 1) ^ state) & 0x7f);
    }

    uint32_t playing = CALL(AttackDisplay_IsPlaying);
    if (playing != 0) {
        return playing;
    }
    END_COMMAND();
    return Command_State;
}
