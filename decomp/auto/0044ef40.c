#include "../decomp.h"

/* maps an event id (6, 7, 9, 0x19) to a code and passes it to 0x5c03d0 */
GAME_FN(0x44ef40, CDECLCALL, void, Event_Dispatch, (uint32_t id)) {
    switch (id) {
    case 6:
        CALL(sub_5c03d0, 0x10000010, 0);
        break;
    case 7:
        CALL(sub_5c03d0, 0x1000000f, 0);
        break;
    case 9:
        CALL(sub_5c03d0, 0x10000009, 0);
        break;
    case 0x19:
        CALL(sub_5c03d0, 0x1000000a, 0);
        break;
    default:
        break;
    }
}
