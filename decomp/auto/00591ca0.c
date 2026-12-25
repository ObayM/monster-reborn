#include "../decomp.h"

/* Returns a 12-bit table entry selected by bits 15/14 of param_2, otherwise clears the low 16 bits. */
GAME_FN(0x591ca0, CDECLCALL, uint32_t, sub_591ca0, (uint32_t param_1, uint32_t param_2)) {
    if ((param_2 & 0x8000u) != 0) {
        uint32_t idx = (param_2 & 0xfffu) + (param_1 & 1u) * 849u;
        return (&GAME_VAR(uint32_t, Player_Hand))[idx] & 0xfffu;
    }
    if ((param_2 & 0x4000u) != 0) {
        uint32_t idx = (param_2 & 0xfffu) * 36u + (param_1 & 1u) * 849u;
        return (&GAME_VAR(uint32_t, Place_Card))[idx] & 0xfffu;
    }
    return param_2 & 0xffff0000u;
}
