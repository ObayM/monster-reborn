#include "../decomp.h"

GAME_FN(0x5a0140, CDECLCALL, uint32_t, Menu_ActionsAtCursor, (void)) {
    uint32_t u = CALL(Cursor_GetCard);
    return CALL(Menu_ActionsForCard, u);
}
