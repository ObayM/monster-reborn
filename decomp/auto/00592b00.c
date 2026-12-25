#include "../decomp.h"

/* calls a two-arg handler when a per-object flag allows it, or after a global check succeeds */
GAME_FN(0x592b00, CDECLCALL, uint32_t, sub_592b00, (uint32_t param_1, uint32_t param_2, uint32_t param_3)) {
    uint8_t flag = GAME_VAR(uint8_t, Duel_Seats);
    uint32_t bits = ((uint32_t)flag >> 1) & 3;
    uint32_t shift = FIELD(uint8_t, param_1, 2) & 1;

    if (((bits >> shift) & 1) == 0) {
        if (CALL(Pick_IsConfirmed) == 0) {
            return 0;
        }
    }
    CALL(Effect_AddTarget, param_1, param_2, param_3);
    return 1;
}
