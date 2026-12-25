#include "../decomp.h"

GAME_FN(0x40ce10, CDECLCALL, uint32_t, CardAnim_MoveToPlace, (uint32_t card, uint16_t *from, uint16_t *to)) {
    CardAnim_State = (uint16_t)((CardAnim_State & 0xff09) | 8);
    CardAnim_Arg = card & 0xffff;
    GAME_VAR(uint16_t, ADDR(CardAnim_From)) = *from;
    uint32_t state = (GAME_VAR(uint8_t, ADDR(CardAnim_State)) & 0xfe) | 1;
    CardAnim_To = *to;
    CardAnim_State = (uint16_t)state;
    return state;
}
