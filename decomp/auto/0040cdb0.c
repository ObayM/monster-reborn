#include "../decomp.h"

GAME_FN(0x40cdb0, CDECLCALL, void, Command_ShowCardMove, (uint32_t card, uint16_t *from, uint16_t *to)) {
    CardAnim_State = (uint16_t)((CardAnim_State & 0xff07) | 6);
    CardAnim_Arg = card & 0xffff;
    GAME_VAR(uint16_t, ADDR(CardAnim_From)) = *from;
    CardAnim_To = *to;
    CardAnim_State = 7;
}
