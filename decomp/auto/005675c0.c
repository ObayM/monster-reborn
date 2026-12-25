#include "../decomp.h"

GAME_FN(0x5675c0, CDECLCALL, void, Card_Copy, (uint32_t *dst, uint32_t *src)) {
    *dst = *src;
}
