#include "../types/attack_display.h"

/* Back to waiting for an attacker to be picked. */
GAME_FN(0x413ad0, THISCALL, void, AttackDisplay_ClearPick, (void *self)) {
    AttackDisplay *display = AttackDisplay_Instance;
    display->state = ATTACK_PICK_ATTACKER;
    display->timer = 0;
    display->target_place = -1;
    display->place = -1;
}
