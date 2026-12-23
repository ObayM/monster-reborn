#include "../decomp.h"

/* returns 1 if the card at idx has ID 0x2d6..0x2d8 or 0x2fe, else 0 */
GAME_FN(0x5675f0, CDECLCALL, uint32_t, Card_IsSpecial_5675f0, (uint32_t idx)) {
    uint32_t id = CALL_CDECL(0x4022e0, idx) & 0xffff;
    if (id >= 0x2d6 && id <= 0x2d8)
        return 1;
    if (id == 0x2fe)
        return 1;
    return 0;
}
