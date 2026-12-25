#include "../decomp.h"

GAME_FN(0x5797e0, CDECLCALL, uint32_t, Hand_PostShuffle, (uint32_t param_1)) {
    uint32_t rnd;
    uint32_t id;

    rnd = CALL(rand_5c3c02);
    id = (param_1 != 0) ? 0x80c6u : 0x00c6u;
    return CALL(Event_Post, id, rnd, rnd >> 16, 0);
}
