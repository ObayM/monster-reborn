#include "../decomp.h"

/* calls two initialization helpers in sequence, tail-calling the second */
GAME_FN(0x558b00, CDECLCALL, uint32_t, WipeCosines_StaticInit, (void)) {
    CALL(WipeCosines_ConstructGlobal);
    guest_shift(4);   /* a jmp */
    return CALL(WipeCosines_AtExit);
}
