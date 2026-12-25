#include "../decomp.h"

GAME_FN(0x5bfcc0, CDECLCALL, uint32_t, Dialog_SetAnswer, (uint32_t param_1)) {
    Dialog_Answer = (uint16_t)param_1;
    return CALL(Cursor_Set, Cursor_Player, Cursor_Place, Cursor_Index);
}
