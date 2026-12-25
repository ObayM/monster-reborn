#include "../types/duel.h"

/* asks for a Raigeki-like wipe when it would otherwise lose soon, it is behind, or the other side has over two monsters */
GAME_FN(0x5b50a0, CDECLCALL, uint32_t, Cpu_WantsRaigeki, (Effect *effect)) {
    if (CALL(Cpu_WouldLoseNextTurn, FIELD(uint8_t, effect, 2) & 1) != 0)
        return 1;
    if ((int32_t)CALL(Cpu_CompareFields, FIELD(uint8_t, effect, 2) & 1) < 0)
        return 1;
    return (int32_t)CALL(Field_CountMonsters, 1 - (FIELD(uint8_t, effect, 2) & 1)) > 2;
}
