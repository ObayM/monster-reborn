#include "../types/duel.h"

GAME_FN(0x5a0090, CDECLCALL, void, Menu_Refresh, (void)) {
    if (CALL(Menu_FillForCursor) == 0) {
        DUEL.menu.is_open = 0;
        DUEL.menu.step = 0;
        DUEL.menu.actions = 0;
    }
}
