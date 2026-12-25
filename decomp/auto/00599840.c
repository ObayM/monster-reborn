#include "../types/chain.h"

GAME_FN(0x599840, CDECLCALL, uint32_t, Ritual_LevelsLeft, (void)) {
    return CHAIN_STATE.run_count;
}
