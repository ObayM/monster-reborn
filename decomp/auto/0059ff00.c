#include "../types/duel.h"

GAME_FN(0x59ff00, CDECLCALL, void, Menu_DoSwitchPosition, (uint32_t action)) {
    uint16_t action16 = (uint16_t)action;
    if (action16 >= MENU_TO_DEFENSE && action16 <= MENU_TO_ATTACK) {
        CALL(Monster_SwitchPosition, DUEL.menu.player, DUEL.menu.index, 0, 0, 1);
    }
    DUEL.menu.is_picked = 0;
}
