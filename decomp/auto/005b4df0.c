#include "../types/duel.h"

/* worth it when the other side has monsters that could attack */
GAME_FN(0x5b4df0, CDECLCALL, uint32_t, Cpu_WantsDarkDoor, (Effect *effect, uint32_t value)) {
    if (CALL(Cpu_HasNoCopyOut, effect, value) != 0 &&
        (int32_t)CALL(Field_CountMonstersIf, 1 - effect->player, 0, 1) > 0) {
        return 1;
    }
    return 0;
}
