#include "../types/attack_display.h"

/* Gets the attack animation ready for this player's attack. */
GAME_FN(0x413a90, CDECLCALL, void, AttackDisplay_Begin, (int32_t value)) {
    AttackDisplay *display = AttackDisplay_Instance;
    display->player = value;
    display->state = ATTACK_PICK_ATTACKER;
    display->target_player = (value == 0);
    display->timer = 0;
    display->target_place = -1;
    display->place = -1;
}
