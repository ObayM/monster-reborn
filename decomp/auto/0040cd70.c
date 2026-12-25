#include "../decomp.h"

/* Starts a card animation: the low state byte gets the kind in bits 1 to 7 and the running bit, the step byte is cleared */
GAME_FN(0x40cd70, CDECLCALL, uint32_t, CardAnim_Start, (uint32_t kind, uint32_t arg)) {
    uint8_t state = (uint8_t)(kind * 2 + 1);

    CardAnim_Arg = arg;
    CardAnim_State = state;
    return state;
}
