#include "../decomp.h"

/* Updates a global state block from three arguments and toggles flag bits in its header word */
GAME_FN(0x40ce10, CDECLCALL, uint32_t, sub_40ce10, (uint32_t param_1, uint16_t *param_2, uint16_t *param_3)) {
    uint16_t old_word = GAME_VAR(uint16_t, 0xa5506a);
    uint32_t word = ((uint32_t)old_word & 0xff09u) | 8u;
    uint32_t value1 = param_1 & 0xffffu;

    GAME_VAR(uint16_t, 0xa5506a) = (uint16_t)word;
    GAME_VAR(uint32_t, 0xa5506c) = value1;

    uint16_t value2 = *param_2;
    GAME_VAR(uint16_t, 0xa55070) = value2;

    uint8_t low = GAME_VAR(uint8_t, 0xa5506a);
    uint16_t value3 = *param_3;
    GAME_VAR(uint16_t, 0xa55072) = value3;

    uint32_t result = ((uint32_t)low & 0xfeu) | 1u;
    GAME_VAR(uint16_t, 0xa5506a) = (uint16_t)result;
    return result;
}
