#include "../decomp.h"

/* allocates a 12-byte node; first field defaults to itself if param_1 is NULL, second defaults to itself if param_2 is NULL */
GAME_FN(0x4a9b90, STDCALL, uint32_t *, Node_Create_4a9b90, (uint32_t *a, uint32_t b)) {
    uint32_t *node = (uint32_t *)CALL_CDECL(0x54a1d0, 0xc);
    uint32_t *v = a;
    if (v == NULL) {
        v = node;
    }
    node[0] = (uint32_t)v;
    if (b != 0) {
        node[1] = b;
        return node;
    }
    node[1] = (uint32_t)node;
    return node;
}
