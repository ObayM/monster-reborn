#include "../types/duel.h"

/* takes the spell Magician of Faith is after */
GAME_FN(0x5b3250, CDECLCALL, uint32_t, Cpu_WantsGraverobberFirst, (const Effect *effect, const Effect *target)) {
    if (target == NULL) {
        return 0;
    }
    if (effect->player == target->player) {
        return 0;
    }
    if ((uint16_t)CALL(Card_Kind, target->id) != KIND_MAGICIAN_OF_FAITH) {
        return 0;
    }
    Cpu_GraverobberPick = target->targets[0] & 0xfff;
    return 1;
}
