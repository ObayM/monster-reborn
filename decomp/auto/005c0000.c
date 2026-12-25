#include "../decomp.h"

/* calls two initialization helpers in sequence, tail-calling the second */
GAME_FN(0x5c0000, CDECLCALL, uint32_t, sub_5c0000, (void)) {
    CALL(Input_UpdateState);
    guest_shift(4);   /* a jmp */
    return CALL(StateDispatch_5bc700);
}
