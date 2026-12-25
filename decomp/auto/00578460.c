#include "../decomp.h"

GAME_FN(0x578460, CDECLCALL, void, Player_PayLife, (uint32_t param1, int32_t param2)) {
    if (param2 != 0) {
        uint32_t clamped = (uint32_t)param2;
        if (param2 > 0xffff) {
            clamped = 0xffff;
        }
        uint32_t flags = (param1 != 0) ? 0x8043 : 0x0043;
        CALL(Event_Post, flags, clamped, 0, 0);
    }
}
