#include "../decomp.h"

/* conditionally rearranges packed byte data, then tail-calls Command_PlaySpell */
GAME_FN(0x405c60, CDECLCALL, uint32_t, Command_PlaySpellPacked, (void)) {
    if ((GAME_VAR(uint8_t, ADDR(Command_State)) & 0x7f) == 0) {
        uint8_t a4 = GAME_VAR(uint8_t, ADDR(Event_Arg2));
        uint8_t a5 = GAME_VAR(uint8_t, 0xa550a5);
        uint8_t a6 = GAME_VAR(uint8_t, ADDR(Event_Arg3));

        GAME_VAR(uint16_t, ADDR(Event_Arg2)) =
            (uint16_t)(((uint16_t)(a4 & 0x0f) << 8) | (uint16_t)(a4 >> 4));
        Event_Arg3 =
            (uint16_t)(((uint16_t)a6 << 8) | (uint16_t)(a5 & 1));
    }
    return CALL(Command_PlaySpell);
}
