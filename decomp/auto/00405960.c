#include "../decomp.h"

/* unpacks the bytes at Event_Arg2 into nibble/bit fields, then invokes Command_NormalSummon */
GAME_FN(0x405960, CDECLCALL, uint32_t, Command_NormalSummonPacked, (void)) {
    if ((GAME_VAR(uint8_t, ADDR(Command_State)) & 0x7f) == 0) {
        uint8_t b0 = GAME_VAR(uint8_t, ADDR(Event_Arg2));
        uint8_t b1 = GAME_VAR(uint8_t, 0xa550a5);
        uint16_t w0 = (uint16_t)((uint16_t)(b0 >> 4) | ((uint16_t)(b0 & 0x0f) << 8));
        uint16_t w1 = (uint16_t)((uint16_t)(b1 & 1) | ((uint16_t)((b1 >> 1) & 1) << 8));
        GAME_VAR(uint16_t, ADDR(Event_Arg2)) = w0;
        Event_Arg3 = w1;
    }
    return CALL(Command_NormalSummon);
}
