#include "../types/duel.h"

/* Destruction Punch can be used in answer to the turn player's fighter, and only while its low value word is below its high one */
GAME_FN(0x583370, CDECLCALL, uint32_t, CanUse_DestructionPunch, (Effect *effect, Effect *cause, uint32_t step)) {
    (void)cause;
    if (step == 0 && effect->index == 13) {
        uint32_t turn_player = DUEL.phase.player;
        if (effect->player != turn_player) {
            uint8_t *fighter_flags = &Fighter1_Flags - turn_player * 0x10;
            if ((*fighter_flags & 0x20) && FIELD(uint16_t, effect, 0x10) < FIELD(uint16_t, effect, 0x12))
                return 1;
        }
    }
    return 0;
}
