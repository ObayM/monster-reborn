#include "../types/attack_display.h"

/* remembers who attacks; restarts the timer if no attacker was set yet */
GAME_FN(0x413af0, CDECLCALL, void, AttackDisplay_SetAttacker, (int32_t value)) {
    AttackDisplay *display = AttackDisplay_Instance;
    int32_t old = display->place;
    display->state = ATTACK_HAS_ATTACKER;
    if (old < 0) {
        display->timer = 0;
    }
    display->place = value;
}
