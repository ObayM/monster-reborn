#include "../decomp.h"

GAME_FN(0x41f550, CDECLCALL, uint32_t, ChainMarks_ResumeLink, (uint32_t player, uint32_t position, uint32_t number)) {
    return CALL(ChainMarks_Resume, ChainMarks_Instance, player, position, number);
}
