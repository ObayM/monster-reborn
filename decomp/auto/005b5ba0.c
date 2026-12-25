#include "../types/duel.h"

GAME_FN(0x5b5ba0, CDECLCALL, uint32_t, Cpu_WantsSuperConductorTyranno, (Effect *effect)) {
    uint32_t player = FIELD(uint8_t, effect, 2) & 1;
    if (PLAYER_OF(player ^ 1)->life <= 1200)
        return 1;
    return (int32_t)CALL(Field_CountMonsters, player) >= 3;
}
