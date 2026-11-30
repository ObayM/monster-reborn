#include "../decomp.h"

/* if the card's type is 0x16 and the check at 0x56c460 passes, return 0; otherwise defer to 0x56d790 */
GAME_FN(0x56d740, CDECLCALL, uint32_t, sub_56d740_56d740, (uint32_t param1, uint32_t param2, uint32_t param3)) {
    uint32_t id = CALL_CDECL(0x402460, param3);
    uint16_t v = (uint16_t)CALL_CDECL(0x4025d0, id);
    if (v == 0x16) {
        if (CALL_CDECL(0x56c460, param1, param2) != 0) {
            return 0;
        }
    }
    return CALL_CDECL(0x56d790, param1, param2, param3);
}
