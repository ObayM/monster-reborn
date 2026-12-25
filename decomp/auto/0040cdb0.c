#include "../decomp.h"

GAME_FN(0x40cdb0, CDECLCALL, void, Command_ShowCardMove, (uint32_t a, uint16_t *p2, uint16_t *p3)) {
    uint16_t old = CardAnim_State;
    CardAnim_State = (uint16_t)((old & 0xff07) | 6);
    CardAnim_Arg = a & 0xffff;
    GAME_VAR(uint16_t, ADDR(CardAnim_From)) = *p2;
    uint16_t v = *p3;
    CardAnim_To = v;
    CardAnim_State = 7;
}
