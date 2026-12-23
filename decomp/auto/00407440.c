#include "../decomp.h"

/* updates card state and walks a list of objects, clearing a global flag if none reports busy */
GAME_FN(0x407440, CDECLCALL, void, sub_407440, (void)) {
    uint32_t lo, esi, r, ecx_v, id, v, base, p, obj, vtbl;
    uint8_t dl, res;

    lo = GAME_VAR(uint32_t, 0xa550a0);
    esi = ((lo & 0xffffu) >> 15);
    r = CALL_CDECL(0x402460, lo >> 16) & 0xffffu;

    ecx_v = GAME_VAR(uint32_t, 0xa550a4) & 0xffffu;
    dl = (uint8_t)GAME_VAR(uint32_t, 0xa558ac);

    if ((dl & 0x7f) == 0) {
        id = CALL_CDECL(0x4022e0, r) & 0xffffu;
        CALL_CDECL(0x403c80, esi, id, ecx_v);
        v = GAME_VAR(uint32_t, 0xa558ac);
        GAME_VAR(uint32_t, 0xa558ac) = v ^ (((v + 1u) ^ v) & 0x7fu);
    }

    base = GAME_VAR(uint32_t, 0x5f3280);
    p = FIELD(uint32_t, (void *)base, 0x132c);
    if (p != FIELD(uint32_t, (void *)base, 0x1330)) {
        do {
            obj = FIELD(uint32_t, (void *)p, 4);
            vtbl = FIELD(uint32_t, (void *)obj, 0);
            res = (uint8_t)CALL_THIS(FIELD(uint32_t, (void *)vtbl, 4), (void *)obj);
            if (res != 0) {
                return;
            }
            p += 0x10;
        } while (p != FIELD(uint32_t, (void *)base, 0x1330));
    }

    v = GAME_VAR(uint32_t, 0xa558ac);
    GAME_VAR(uint32_t, 0xa558ac) = v & 0xffffbfffu;
}
