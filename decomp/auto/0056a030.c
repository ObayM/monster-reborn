#include "../decomp.h"

GAME_FN(0x56a030, CDECLCALL, uint32_t, Field_FindFreeZone, (uint32_t side)) {
    int32_t i;
    if (GAME_VAR(uint8_t, Duel_Flags) & 1) {
        for (i = 0; i < 5; i++) {
            if (CALL(Zone_IsFree, side, (uint32_t)i) != 0) {
                uint32_t v = GAME_VAR(uint32_t, Battle_State) & 0xffff;
                if (side == (v & 1) && (uint32_t)i == ((v >> 8) & 7) &&
                    (GAME_VAR(uint32_t, Battle_AttackerCard) & 0xfff) != 0)
                    continue;
                if (side == ((v >> 1) & 1) && (uint32_t)i == ((v >> 11) & 7) &&
                    (GAME_VAR(uint32_t, Battle_TargetCard) & 0xfff) != 0)
                    continue;
                return (uint32_t)i;
            }
        }
    }
    for (i = 0; i < 5; i++) {
        if (CALL(Zone_IsFree, side, (uint32_t)i) != 0)
            return (uint32_t)i;
    }
    return 0xffffffff;
}
