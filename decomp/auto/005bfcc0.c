#include "../decomp.h"

GAME_FN(0x5bfcc0, CDECLCALL, uint32_t, Dialog_SetAnswer, (uint32_t param_1)) {
    GAME_VAR(uint16_t, Dialog_Answer) = (uint16_t)param_1;
    return CALL(Cursor_Set, GAME_VAR(uint32_t, Cursor_Player), GAME_VAR(uint32_t, Cursor_Place), GAME_VAR(uint32_t, Cursor_Index));
}
