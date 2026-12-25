#include "../decomp.h"

/* Updates a global state block from three arguments and toggles flag bits in its header word */
GAME_FN(0x40ce10, CDECLCALL, uint32_t, CardAnim_MoveToPlace, (uint32_t param_1, uint16_t *param_2, uint16_t *param_3)) {
    uint16_t old_word = CardAnim_State;
    uint32_t word = ((uint32_t)old_word & 0xff09u) | 8u;
    uint32_t value1 = param_1 & 0xffffu;

    CardAnim_State = (uint16_t)word;
    CardAnim_Arg = value1;

    uint16_t value2 = *param_2;
    GAME_VAR(uint16_t, ADDR(CardAnim_From)) = value2;

    uint8_t low = GAME_VAR(uint8_t, ADDR(CardAnim_State));
    uint16_t value3 = *param_3;
    CardAnim_To = value3;

    uint32_t result = ((uint32_t)low & 0xfeu) | 1u;
    CardAnim_State = (uint16_t)result;
    return result;
}
