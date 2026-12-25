#include "../types/duel.h"

/* picks a random table place, on either side, that the effect may be used on */
GAME_FN(0x5b3ef0, CDECLCALL, uint32_t, Cpu_PickRandomTarget, (Effect *effect, uint32_t player)) {
    int32_t places[11];
    for (int32_t i = 0; i < 11; i++) places[i] = i;
    for (int32_t i = 10; i > 0; i--) {
        int32_t j = (int32_t)CALL(Rand_Range, i + 1);
        int32_t swap = places[i];
        places[i] = places[j];
        places[j] = swap;
    }

    for (uint32_t side = 0; side < 2; side++) {
        uint32_t who = player ^ side;
        for (int32_t i = 0; i < 11; i++) {
            if (CALL(Effect_IsTarget, effect, who, places[i]) != 0) {
                CALL(Effect_AddTarget, effect, who, places[i]);
                return 1;
            }
        }
    }
    return 0;
}
