#include "../decomp.h"

/* checks both callback selections of a card: needs >=2 matches on its own side to then score 2 if the other side has >=1 */
GAME_FN(0x5806c0, CDECLCALL, int32_t, Card_TestBothCallbacks_5806c0, (uint16_t *card)) {
    uint32_t sel = FIELD(uint8_t, card, 2) & 1;
    int32_t r = (int32_t)CALL_CDECL(0x59dd20, card, sel);
    if (r < 2) {
        return 0;
    }
    r = (int32_t)CALL_CDECL(0x59dd20, card, 1 - sel);
    return (r >= 1) ? 2 : 0;
}
