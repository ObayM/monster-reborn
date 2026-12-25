#include "../decomp.h"

/* adjusts this by the offset stored just before it and tail-calls NetConn_Setup, preserving EDX */
GAME_FN(0x491d80, FASTCALL, uint32_t, sub_491d80, (uint32_t self, uint32_t edx, uint32_t arg)) {
    uint32_t delta = *(uint32_t *)(self - 4);
    return CALL_FAST(AT_NetConn_Setup, self - delta, edx, arg);
}
