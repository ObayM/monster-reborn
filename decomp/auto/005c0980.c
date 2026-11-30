#include "../decomp.h"

/* checks every active entry of type 2 in the global 0x18-byte entry table; returns 0 as soon as the check at 0x5c0a90 fails */
GAME_FN(0x5c0980, CDECLCALL, uint32_t, sub_5c0980_5c0980, (uint32_t arg)) {
    int32_t i = 0;
    uint32_t off = 0;
    uint32_t cnt = CALL_CDECL(0x5c09f0);
    uint32_t r;
    if ((int32_t)cnt <= 0)
        return cnt & ~0xffu | 1;
    for (;;) {
        uint8_t *base = GAME_VAR(uint8_t *, 0xa5388c);
        uint8_t *ent = base + off;
        uint32_t *obj = *(uint32_t **)(ent + 4);
        uint32_t *vt = (uint32_t *)obj[0];
        uint32_t al = CALL_THIS(vt[0x1c / 4], obj) & 0xff;
        if (al != 0 && *(int32_t *)(ent + 8) == 2) {
            uint32_t slot = (uint32_t)ent;
            r = CALL_CDECL(0x5c0a90, &slot, arg);
            if ((r & 0xff) == 0)
                return r & ~0xffu;
        }
        i++;
        off += 0x18;
        cnt = CALL_CDECL(0x5c09f0);
        if (!(i < (int32_t)cnt))
            break;
    }
    return cnt & ~0xffu | 1;
}
