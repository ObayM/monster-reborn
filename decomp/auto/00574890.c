#include "../decomp.h"

/* validates a code/entry, then posts an event with derived flags */
GAME_FN(0x574890, CDECLCALL, void, sub_574890, (uint32_t param_1, uint32_t param_2, uint32_t param_3, uint32_t param_4)) {
    int32_t r = (int32_t)CALL(FindTableEntry_56dc10, param_1, param_2, param_3 & 0xff, (param_3 >> 8) & 0xff);
    if (r >= 0) {
        uint32_t p1 = ((param_1 != 0) ? 0x8000u : 0u) | 0x87u;
        uint32_t p2 = param_3;
        uint32_t p3 = ((param_2 & 0xffu) << 8) | (param_1 & 0xffu);
        uint32_t p4 = ((param_4 == 0 ? 1u : 0u) << 8) | 1u;
        CALL(Event_Post_5b9170, p1, p2, p3, p4);
    }
}
