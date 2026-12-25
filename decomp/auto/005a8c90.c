#include "../decomp.h"

/* asks with 59deb0 until it's done, then sends the answer as 0xf073 */
GAME_FN(0x5a8c90, CDECLCALL, uint32_t, Ask_5a8c90, (void))
{
    uint32_t two = GAME_VAR(uint8_t, 0xa58298) & 1;
    uint8_t step = GAME_VAR(uint8_t, 0xa58297);
    if (step == 2) CALL(sub_5bd090, 0xf073, 0xa58264, (two + 1) * 0x14);
    if (step >= 2) return 1;
    if (!step) { GAME_VAR(uint16_t, 0xa55c8a) = 0x80; GAME_VAR(uint8_t, 0xa58297) = 1; }
    GAME_VAR(uint8_t, 0xa55c8a) = CALL(Card_Dispatch_59deb0, 0xa58264, two ? 0xa58278 : 0);
    if (!GAME_VAR(uint8_t, 0xa55c8a)) GAME_VAR(uint8_t, 0xa58297)++;
    return 0;
}
