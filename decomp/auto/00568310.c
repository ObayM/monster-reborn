#include "../decomp.h"

/* returns 1 if card id is in a specific set of ids, else 0 */
GAME_FN(0x568310, CDECLCALL, uint32_t, Card_IsInSet_568310, (uint32_t idx)) {
    uint32_t id = CALL_CDECL(0x4022e0, idx) & 0xffff;
    if (id == 0x596) return 1;
    if (id > 0x596) {
        switch (id) {
        case 0x599:
        case 0x59f:
        case 0x5a4:
        case 0x60b:
            return 1;
        default:
            return 0;
        }
    }
    if (id == 0x28b || id == 0x51 || id == 0x186) return 1;
    if (id > 0x28b) return id == 0x34d;
    return 0;
}
