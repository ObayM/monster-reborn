#include "../decomp.h"

/* Dispatches based on flag bits at offset 2, updating related flags when selected. */
GAME_FN(0x594780, CDECLCALL, uint32_t, sub_594780, (uint8_t *param_1, uint32_t param_2)) {
    uint16_t word = *(uint16_t *)(param_1 + 2);

    if ((word & 0x3000) == 0x1000) {
        uint32_t result = CALL(Place_AttachedTo, word & 1u, (word >> 1) & 0x1fu);
        uint32_t bx = result & 0xffffu;

        word = *(uint16_t *)(param_1 + 2);
        CALL(CheckFlag_577b30, word & 1u, (word >> 1) & 0x1fu);

        CALL(CheckFlag_577b30, bx & 0xffu, (bx >> 8) & 0xffu);
        return 1;
    }

    return CALL(Ask_593a20, (uint32_t)param_1, param_2);
}
