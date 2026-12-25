#include "../decomp.h"

/* carries out one step of what the other player still has to answer: cost, target, chain or effect */
GAME_FN(0x5a8d70, CDECLCALL, uint32_t, Pending_RunNext, (void)) {
    uint32_t waiting = Pending_Questions;

    if (waiting & 0x20000) {
        if (CALL(Pending_AskCost)) Pending_Questions &= ~0x20000u;
        return 1;
    }
    if (waiting & 0x8000) {
        if (CALL(Pending_AskTarget)) Pending_Questions &= ~0x8000u;
        return 1;
    }
    if (waiting & 0x200) {
        if (CALL(Chain_Ask)) Pending_Questions &= ~0x200u;
        return 1;
    }
    if (waiting & 0x80000) {
        if (CALL(Pending_RunEffect)) Pending_Questions &= ~0x80000u;
        return 1;
    }
    return 0;
}
