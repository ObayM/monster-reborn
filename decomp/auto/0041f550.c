#include "../decomp.h"

GAME_FN(0x41f550, CDECLCALL, uint32_t, ChainMarks_ResumeLink, (uint32_t a, uint32_t b, uint32_t c)) {
    return CALL(ChainMarks_Resume, (uint32_t)ChainMarks_Instance, a, b, c);
}
