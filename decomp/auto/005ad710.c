#include "../types/summon.h"

/* the other computer started it */
GAME_FN(0x5ad710, CDECLCALL, void, Summon_StartReceived, (void)) {
    uint16_t state = SUMMON.state;
    SUMMON.negate_step &= 0x8000;
    SUMMON.was_defense &= 0xff00;
    SUMMON.state = (state & 0xf01f) | 3;
}
