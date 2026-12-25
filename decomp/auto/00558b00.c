#include "../decomp.h"

/* calls two initialization helpers in sequence, tail-calling the second */
GAME_FN(0x558b00, CDECLCALL, uint32_t, sub_558b00, (void)) {
    CALL(ClearFlags_558b10);
    guest_shift(4);   /* a jmp */
    return CALL(sub_558b20);
}
