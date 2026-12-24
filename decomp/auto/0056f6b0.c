#include "../decomp.h"

/* calls Duel_CalcCardValue into a 3-word stack buffer and returns the third word */
GAME_FN(0x56f6b0, CDECLCALL, uint32_t, Duel_GetCardValue_56f6b0, (uint32_t player, int32_t idx)) {
    uint8_t *frame = (uint8_t *)guest_frame();
    CALL_CDECL(0x56dd30, player, idx, frame);
    return *(uint32_t *)(frame + 8);
}
