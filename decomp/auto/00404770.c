#include "../decomp.h"

typedef struct SharedRef SharedRef;
struct SharedRef {
    void **vtbl;        /* 0x00 */
    void **obj;         /* 0x04 */
    SharedRef *next;    /* 0x08 */
    SharedRef *prev;    /* 0x0c */
};

/* per-frame tick: every 128 ticks queue a new object on the game's list, otherwise poll list entries */
GAME_FN(0x404770, CDECLCALL, void, sub_404770_404770, (void)) {
    if ((GAME_VAR(uint32_t, 0xa558ac) & 0x7f) == 0) {
        uint16_t w = GAME_VAR(uint16_t, 0xa550a2);
        if (w < 3) {
            int32_t s = w;
            uint8_t a = (uint8_t)(~GAME_VAR(uint8_t, 0xa54e5c)) & 1;
            uint8_t c = (uint8_t)(GAME_VAR(uint16_t, 0xa550a0) >> 15);
            if (c == a) {
                if (s < 2) s = (s == 0);
                else s = 2;
            }
            uint32_t mem = CALL_CDECL(0x54a1d0, 0xa8);
            uint32_t obj;
            if (mem != 0) obj = CALL_THIS(0x451b80, mem, (uint32_t)s, 0);
            else obj = 0;
            uint32_t g = GAME_VAR(uint32_t, 0x5f3280);
            SharedRef local;
            uint32_t list = g + 0x1328;
            local.prev = NULL;
            local.vtbl = (void **)0x5da438;
            local.next = NULL;
            local.obj = NULL;
            CALL_THIS(GAME_VAR(uint32_t, 0x5da43c), &local);
            if (obj != 0) {
                local.obj = (void **)obj;
                local.prev = &local;
                local.next = &local;
            }
            CALL_THIS(0x40c3e0, list, FIELD(uint32_t, list, 8), &local);
            local.vtbl = (void **)0x5da438;
            CALL_THIS(0x443050, &local);
        }
        {
            uint32_t v = GAME_VAR(uint32_t, 0xa558ac);
            uint32_t d = ((v + 1) ^ v) & 0x7f;
            GAME_VAR(uint32_t, 0xa558ac) = v ^ d;
        }
        return;
    } else {
        uint32_t g = GAME_VAR(uint32_t, 0x5f3280);
        uint32_t it = FIELD(uint32_t, g, 0x132c);
        uint32_t endp = g + 0x1330;
        uint32_t end = FIELD(uint32_t, g, 0x1330);
        while (it != end) {
            uint32_t o = FIELD(uint32_t, it, 4);
            uint32_t vt = FIELD(uint32_t, o, 0);
            uint32_t r = CALL_THIS(FIELD(uint32_t, vt, 4), o);
            if ((r & 0xff) != 0) return;
            end = FIELD(uint32_t, endp, 0);
            it += 0x10;
        }
        GAME_VAR(uint32_t, 0xa558ac) = GAME_VAR(uint32_t, 0xa558ac) & 0xffffbfff;
    }
}
