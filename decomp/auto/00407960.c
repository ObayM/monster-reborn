#include "../cards.h"

/* puts a direct attack, the monster against the player, on the attack display */
GAME_FN(0x407960, CDECLCALL, void, Command_DeclareDirectAttack, (void)) {
    uint32_t player = (Event_Current & 0xffffu) >> 15;
    uint32_t attacker_place = Event_Arg1;
    if ((GAME_VAR(uint8_t, ADDR(Command_State)) & 0x7f) == 0) {
        GAME_VAR(uint8_t, ADDR(Battle_State)) |= 4u;
        uint32_t flip = (GAME_VAR(uint8_t, ADDR(Battle_State)) ^ player) & 1u;
        GAME_VAR(uint16_t, ADDR(Battle_State)) ^= (uint16_t)flip;

        /* bit 3: direct attack, 5: against the player, bit 1 the other player, 8 to 10 the attacker's place */
        uint32_t other_side = ((uint32_t)(int32_t)((int8_t)(player + 1) * (int8_t)0xfe)) & 2u;
        uint32_t kept = Battle_State & 0xe8fdu;
        uint32_t place_bits = ((attacker_place & 7u) | 0x28u) << 8;
        GAME_VAR(uint16_t, ADDR(Battle_State)) = (uint16_t)((other_side ^ kept) | place_bits);

        CALL(AttackDisplay_SetAttacker, attacker_place);
        CALL(AttackDisplay_SetTarget, 1 - player, 0xffffffffu);

        /* bump the 7-bit step counter */
        uint32_t state = Command_State;
        Command_State = state ^ (((state + 1) ^ state) & 0x7f);
    }
    if (CALL(AttackDisplay_IsPlaying) == 0) {
        END_COMMAND();
    }
}
