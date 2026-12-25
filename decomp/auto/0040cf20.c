#include "../decomp.h"

/* dispatches on mode bits in the byte at CardAnim_State; returns 1 if a handler ran */
GAME_FN(0x40cf20, CDECLCALL, uint32_t, CardAnim_Step, (void)) {
    uint8_t state = GAME_VAR(uint8_t, ADDR(CardAnim_State));
    if (state & 1) {
        switch ((state >> 1) & 0x7f) {
        case 1:
            CALL(CardAnim_StepSlot);
            return 1;
        case 2:
            CALL(CardAnim_StepSlot);
            return 1;
        case 3:
            CALL(CardAnim_StepMove);
            return 1;
        case 4:
            CALL(CardAnim_StepMoveToPlace);
            return 1;
        case 5:
            CALL_CDECL(AT_CardAnim_StepSummon);
            return 1;
        case 6:
            CALL(CardAnim_StepSwap);
            return 1;
        }
    }
    return 0;
}
