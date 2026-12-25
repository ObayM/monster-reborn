#include "../types/chain.h"

// whether the computer wants Torrential Tribute: the other player summoned and the computer's field is not weaker
GAME_FN(0x5b2450, CDECLCALL, uint32_t, Cpu_WantsTorrentialTribute, (Effect *effect)) {
    uint32_t count = CHAIN_STATE.trigger_count;

    for (uint32_t i = 0; i < count; i++) {
        uint32_t kind = CHAIN_STATE.trigger_kinds[i];
        if (kind < TRIGGER_NORMAL_SUMMON || kind > TRIGGER_SPECIAL_SUMMON)
            continue;
        if (effect->player == ((uint32_t)CHAIN_STATE.trigger_places[i] >> 8 & 1))
            return 0;
    }

    return (int32_t)CALL(Cpu_CompareFields, effect->player) < 0;
}
