#include "../types/attack_display.h"

GAME_FN(0x413b80, CDECLCALL, uint32_t, AttackDisplay_IsPlaying, (void)) {
    return VCALL(AttackDisplay_Instance, ATTACKDISPLAY_IS_BUSY) & 0xff;
}
