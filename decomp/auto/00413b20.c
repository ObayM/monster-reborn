#include "../types/attack_display.h"

/* puts the attack display into target picking mode */
GAME_FN(0x413b20, CDECLCALL, void, AttackDisplay_AwaitTarget, (void)) {
    AttackDisplay_Instance->state = ATTACK_PICK_TARGET;
}
