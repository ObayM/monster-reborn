#include "../decomp.h"

GAME_FN(0x5759a0, CDECLCALL, uint32_t, Hand_Remove, (uint32_t p1, int32_t p2, uint32_t *p3, int32_t p4)) {
    uint32_t r = (uint32_t)p2;
    if (p2 >= 0) {
        CALL(Hand_SendToGrave, p1, p3, (uint32_t)(p4 != 0));
        if (p1 == ((*p3 >> 12) & 1)) {
            CALL(Field_CountMagicThorn, p1, 1);
        }
        CALL(Field_RunForcedRequisition, p1);
        r = CALL(Trigger_Post, (uint32_t)(GAME_VAR(uint8_t, Duel_Phase) & 1), 0x1e, p1 & 0xff);
    }
    return r;
}
