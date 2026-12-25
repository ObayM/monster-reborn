#include "../decomp.h"

GAME_FN(0x5a0140, CDECLCALL, uint32_t, Menu_ActionsAtCursor, (void)) {
    return CALL(Menu_ActionsForCard, CALL(Cursor_GetCard));
}
