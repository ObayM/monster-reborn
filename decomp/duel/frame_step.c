/* Input update and one duel step */
#include "../decomp.h"

/* Reads input, then runs one duel step. */
GAME_FN(0x5c0000, CDECLCALL, uint32_t, Duel_UpdateInputAndStep, (void)) {
    CALL(Input_Update);
    guest_shift(4);   /* a jmp */
    return CALL(Duel_Step);
}
