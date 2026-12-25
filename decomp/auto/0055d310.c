#include "../decomp.h"

GAME_FN(0x55d310, CDECLCALL, uint32_t, SceneEntry_Copy, (uint32_t out, uint32_t list)) {
    uint32_t v;
    uint32_t tmp;
    if (out != 0) {
        *(uint32_t *)(out + 0) = ADDR(SceneRef_Vtable);
        if (*(uint32_t *)(list + 8) != 0) {
            *(uint32_t *)(out + 8) = list;
            tmp = *(uint32_t *)(list + 0xc);
            *(uint32_t *)(out + 0xc) = tmp;
            tmp = *(uint32_t *)(list + 0xc);
            *(uint32_t *)(tmp + 8) = out;
            v = *(uint32_t *)(list + 4);
            *(uint32_t *)(list + 0xc) = out;
            *(uint32_t *)(out + 4) = v;
            v = *(uint32_t *)(list + 0x10);
            *(uint32_t *)(out + 0x10) = v;
            return out;
        }
        *(uint32_t *)(out + 8) = 0;
        *(uint32_t *)(out + 0xc) = 0;
        v = *(uint32_t *)(list + 4);
        *(uint32_t *)(out + 4) = v;
        v = *(uint32_t *)(list + 0x10);
        *(uint32_t *)(out + 0x10) = v;
    }
    return out;
}
