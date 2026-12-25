#include "../decomp.h"

/* advances a 7-bit phase counter and kicks an update routine when it wraps; clears bit 14 of the state word if the poll returns 0 */
GAME_FN(0x407ac0, CDECLCALL, uint32_t, sub_407ac0, (void)) {
    if ((GAME_VAR(uint32_t, Command_State) & 0x7f) == 0) {
        uint32_t a = GAME_VAR(uint32_t, Event_Arg2) & 0xffff;
        uint32_t d = GAME_VAR(uint32_t, Event_Current) & 0xffff;
        a += GAME_VAR(uint16_t, Event_Arg1);
        d >>= 15;
        CALL(sub_486cc0, d, a);
        uint32_t v = GAME_VAR(uint32_t, Command_State);
        uint32_t t = ((v + 1) ^ v) & 0x7f;
        GAME_VAR(uint32_t, Command_State) = v ^ t;
    }
    uint32_t r = CALL(sub_486d30);
    if (r == 0) {
        r = GAME_VAR(uint32_t, Command_State) & ~0x4000u;
        GAME_VAR(uint32_t, Command_State) = r;
    }
    return r;
}
