#include "../decomp.h"

/* copies a range of 0x10-byte shared-ref elements and returns one past the last copied element */
GAME_FN(0x422300, STDCALL, uint32_t, Vector_CopyLanGames, (uint8_t *src, uint8_t *srcEnd, uint8_t *dst)) {
    while (src != srcEnd) {
        CALL(SharedRef_CopyLanGame, dst, src);
        src += 0x10;
        dst += 0x10;
    }
    return (uint32_t)dst;
}
