#include "../decomp.h"

/* asks with 59de30 until there is an answer, then sends it as 0xf092 */
GAME_FN(0x5a8b00, CDECLCALL, uint32_t, Ask_5a8b00, (void))
{
    uint32_t extra = GAME_VAR(uint16_t, 0xa58278) ? 0xa58278 : 0;
    uint8_t step = GAME_VAR(uint8_t, 0xa58295);
    if (step == 2) CALL(sub_5bd090, 0xf092, 0xa58264, 0x14);
    if (step >= 2) return 1;
    if (!step) { GAME_VAR(uint16_t, 0xa55c8c) &= 0xff; GAME_VAR(uint16_t, 0xa55c8e) &= 0xff; GAME_VAR(uint8_t, 0xa58295) = 1; }
    int32_t answer = CALL(Card_InvokeHandler, 0xa58264, extra);
    if (answer) { GAME_VAR(uint16_t, 0xa58266) = (GAME_VAR(uint16_t, 0xa58266) & 0x7fff) | (answer > 0) << 15; GAME_VAR(uint8_t, 0xa58295)++; }
    return 0;
}
