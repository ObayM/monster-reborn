#include "../decomp.h"

GAME_FN(0x449780, CDECLCALL, uint32_t, sub_449780, (uint32_t a, uint32_t b)) {
    return CALL(sub_4497a0, GAME_VAR(uint32_t, 0x5f3244), a, b);
}
