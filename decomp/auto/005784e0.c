#include "../decomp.h"

GAME_FN(0x5784e0, CDECLCALL, void, Player_TakeDamage, (uint32_t param_1, int32_t param_2)) {
    if (param_2 != 0) {
        if (param_2 > 0xffff) {
            param_2 = 0xffff;
        }
        uint32_t code = (param_1 != 0) ? 0x8000u : 0u;
        code |= 0x43;
        CALL(Event_Post, code, (uint32_t)param_2, 0, 1);
        uint32_t ecx = GAME_VAR(uint8_t, Duel_Phase) & 1;
        uint32_t packed = ((param_1 & 0xffff) << 16) | ((uint32_t)param_2 & 0xffff);
        CALL(Trigger_Post, ecx, 0x10, packed);
    }
}
