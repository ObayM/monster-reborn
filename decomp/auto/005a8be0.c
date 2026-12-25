#include "../decomp.h"

/* asks with 59de70 until there is an answer, then sends it as 0xf082 */
GAME_FN(0x5a8be0, CDECLCALL, uint32_t, Ask_5a8be0, (void))
{
    uint32_t extra = GAME_VAR(uint16_t, 0xa58278) ? 0xa58278 : 0;
    uint8_t step = GAME_VAR(uint8_t, 0xa58296);
    if (step == 2) CALL(sub_5bd090, 0xf082, 0xa58264, 0x14);
    if (step >= 2) return 1;
    if (!step) { GAME_VAR(uint16_t, 0xa55c8e) = 0; GAME_VAR(uint8_t, 0xa58296) = 1; }
    int32_t answer = CALL(Card_Dispatch_59de70, 0xa58264, extra);
    if (answer) { GAME_VAR(uint16_t, 0xa58268) = (GAME_VAR(uint16_t, 0xa58268) & ~1) | (answer > 0); GAME_VAR(uint8_t, 0xa58296)++; }
    return 0;
}
