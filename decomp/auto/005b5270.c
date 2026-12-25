#include "../types/duel.h"

/* The computer wants Mystic Box when the other side has more than one monster. */
GAME_FN(0x5b5270, CDECLCALL, uint32_t, Cpu_WantsMysticBox, (Effect *effect)) {
    int32_t count = (int32_t)CALL(Field_CountMonsters, effect->player);
    return count > 1;
}
