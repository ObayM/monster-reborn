#include "../decomp.h"

/* updates flag bits in Battle_State from Event_Current and advances the 7-bit counter at Command_State */
GAME_FN(0x407960, CDECLCALL, void, sub_407960, (void)) {
    uint32_t b = GAME_VAR(uint32_t, Event_Current);
    uint32_t hi = GAME_VAR(uint16_t, Event_Arg1);
    uint32_t bit = (b & 0xffff) >> 15;
    if ((GAME_VAR(uint8_t, Command_State) & 0x7f) == 0) {
        GAME_VAR(uint8_t, Battle_State) |= 4;
        uint16_t x = (uint16_t)(((GAME_VAR(uint8_t, Battle_State) ^ bit)) & 1);
        GAME_VAR(uint16_t, Battle_State) ^= x;
        uint32_t t = ((uint32_t)(int32_t)((int8_t)(bit + 1) * (int8_t)0xfe)) & 2;
        uint32_t c = GAME_VAR(uint32_t, Battle_State) & 0xe8fd;
        uint32_t cl = ((hi & 7) | 0x28) & 0xff;
        uint32_t r = (t ^ c) | (cl << 8);
        GAME_VAR(uint16_t, Battle_State) = (uint16_t)r;
        CALL(sub_413af0, hi);
        CALL(sub_413b30, 1 - bit, 0xffffffff);
        uint32_t a = GAME_VAR(uint32_t, Command_State);
        GAME_VAR(uint32_t, Command_State) = a ^ (((a + 1) ^ a) & 0x7f);
    }
    if (CALL(sub_413b80) == 0) {
        GAME_VAR(uint32_t, Command_State) &= 0xffffbfff;
    }
}
