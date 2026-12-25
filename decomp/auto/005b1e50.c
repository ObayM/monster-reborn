#include "../decomp.h"

/* 1 in the opponent's draw phase when the field isn't winning but they have attack monsters */
GAME_FN(0x5b1e50, CDECLCALL, uint32_t, Cpu_WantsRegulationOfTribe, (uint8_t *p))
{
    uint8_t phase = Duel_Phase;
    uint32_t player = p[2] & 1;

    if ((phase & 1) == 1 - player && (phase & 0xe) == 0) {
        if ((int32_t)CALL(Cpu_CompareFields, player) <= 0) {
            if (CALL(Field_CountMonstersIf, 1 - (p[2] & 1), 1, 1) != 0) return 1;
        }
    }
    return 0;
}
