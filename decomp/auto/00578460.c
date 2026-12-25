#include "../decomp.h"

/* forwards an optional clamped value as an event, with a flag derived from param1 */
GAME_FN(0x578460, CDECLCALL, void, sub_578460, (uint32_t param1, int32_t param2)) {
    if (param2 != 0) {
        uint32_t clamped = (uint32_t)param2;
        if (param2 > 0xffff) {
            clamped = 0xffff;
        }
        uint32_t flags = (param1 != 0) ? 0x8043 : 0x0043;
        CALL(Event_Post_5b9170, flags, clamped, 0, 0);
    }
}
