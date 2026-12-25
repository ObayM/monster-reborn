#include "../decomp.h"

/* updates flag bits in Battle_State from Event_Current and advances the 7-bit counter at Command_State */
GAME_FN(0x407960, CDECLCALL, void, Command_DeclareDirectAttack, (void)) {
    uint32_t b = Event_Current;
    uint32_t hi = Event_Arg1;
    uint32_t bit = (b & 0xffff) >> 15;
    if ((GAME_VAR(uint8_t, ADDR(Command_State)) & 0x7f) == 0) {
        GAME_VAR(uint8_t, ADDR(Battle_State)) |= 4;
        uint16_t x = (uint16_t)(((GAME_VAR(uint8_t, ADDR(Battle_State)) ^ bit)) & 1);
        GAME_VAR(uint16_t, ADDR(Battle_State)) ^= x;
        uint32_t t = ((uint32_t)(int32_t)((int8_t)(bit + 1) * (int8_t)0xfe)) & 2;
        uint32_t c = Battle_State & 0xe8fd;
        uint32_t cl = ((hi & 7) | 0x28) & 0xff;
        uint32_t r = (t ^ c) | (cl << 8);
        GAME_VAR(uint16_t, ADDR(Battle_State)) = (uint16_t)r;
        CALL(AttackDisplay_SetAttacker, hi);
        CALL(AttackDisplay_SetTarget, 1 - bit, 0xffffffff);
        uint32_t a = Command_State;
        Command_State = a ^ (((a + 1) ^ a) & 0x7f);
    }
    if (CALL(AttackDisplay_IsPlaying) == 0) {
        Command_State &= 0xffffbfff;
    }
}
