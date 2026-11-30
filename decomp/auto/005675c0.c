#include "../decomp.h"

/* copies one 32-bit word: *dst = *src */
GAME_FN(0x5675c0, CDECLCALL, void, CopyWord_5675c0, (uint32_t *dst, uint32_t *src)) {
    *dst = *src;
}
