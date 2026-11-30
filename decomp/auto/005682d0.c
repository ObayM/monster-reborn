#include "../decomp.h"

/* returns 1 if the card id for idx is one of 0x39, 0x47, 0x1a8 or 0x76d */
GAME_FN(0x5682d0, CDECLCALL, uint32_t, Card_IsSpecialId_5682d0, (uint32_t idx)) {
    uint32_t id = CALL_CDECL(0x4022e0, idx) & 0xffff;
    if ((int32_t)id > 0x1a8) {
        return id == 0x76d;
    }
    if (id == 0x1a8 || id == 0x39 || id == 0x47) {
        return 1;
    }
    return 0;
}
