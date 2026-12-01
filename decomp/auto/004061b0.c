#include "../decomp.h"

/* step of a small state machine: waits for pending list entries, then builds an entry object for the queued card and appends it to the global list */
GAME_FN(0x4061b0, CDECLCALL, void, sub_4061b0, (void)) {
    uint32_t hi = (uint32_t)GAME_VAR(uint16_t, 0xa550a2);
    uint32_t arg0 = (GAME_VAR(uint32_t, 0xa550a0) & 0xffffu) >> 15;
    uint32_t local14 = CALL_CDECL(0x402460, hi) & 0xffffu;
    uint32_t state = GAME_VAR(uint32_t, 0xa558ac) & 0x7fu;
    uint32_t a4 = GAME_VAR(uint32_t, 0xa550a4) & 0xffffu;
    uint32_t kind = (uint32_t)GAME_VAR(uint16_t, 0xa550a6);
    uint32_t buf16p = (uint32_t)(uintptr_t)&ORIG_STACK(uint16_t, 0x16);
    uint32_t local10p = (uint32_t)(uintptr_t)&ORIG_STACK(uint32_t, 0x10);
    uint32_t tmpp = (uint32_t)(uintptr_t)&ORIG_STACK(uint32_t, 0x1c);
    volatile uint32_t *tmp = (volatile uint32_t *)(uintptr_t)tmpp;
    uint32_t base, lst, r, o, v, p;

    if (state == 0) {
        uint32_t c = GAME_VAR(uint32_t, 0xa558ac);
        c ^= ((c + 1) ^ c) & 0x7fu;
        GAME_VAR(uint32_t, 0xa558ac) = c;
    } else if (state != 1) {
        if (state != 2) return;
        base = GAME_VAR(uint32_t, 0x5f3280);
        p = FIELD(uint32_t, base, 0x132c);
        if (p != FIELD(uint32_t, base, 0x1330)) {
            do {
                uint32_t obj = FIELD(uint32_t, p, 4);
                if ((uint8_t)CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, obj, 0), 4), obj)) return;
                p += 0x10;
            } while (p != FIELD(uint32_t, base, 0x1330));
        }
        GAME_VAR(uint32_t, 0xa558ac) = GAME_VAR(uint32_t, 0xa558ac) & 0xffffbfffu;
        return;
    }

    base = GAME_VAR(uint32_t, 0x5f3280);
    p = FIELD(uint32_t, base, 0x132c);
    ORIG_STACK(uint32_t, 0x10) = base + 0x1330;
    if (p != FIELD(uint32_t, base, 0x1330)) {
        do {
            uint32_t obj = FIELD(uint32_t, p, 4);
            if ((uint8_t)CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, obj, 0), 4), obj)) return;
            p += 0x10;
        } while (p != FIELD(uint32_t, base, 0x1330));
    }

    r = CALL_CDECL(0x41cee0, arg0, a4, 0);
    CALL_THIS(0x418b50, r, buf16p);
    ORIG_STACK(uint16_t, 0x10) = ORIG_STACK(uint16_t, 0x16);

    if (kind == 2) {
        o = CALL_CDECL(0x54a1d0, 0x188);
        if (o != 0) {
            v = CALL_THIS(0x44fcc0, o, local14, local10p);
        } else {
            v = 0;
        }
        lst = GAME_VAR(uint32_t, 0x5f3280) + 0x1328;
        CALL_THIS(0x40c3b0, tmpp, 0, 0);
        CALL_THIS(0x544120, tmpp, v);
        CALL_THIS(0x40c3e0, lst, FIELD(uint32_t, lst, 8), tmpp);
        tmp[0] = 0x5da438;
        CALL_THIS(0x443050, tmpp);
    } else {
        o = CALL_CDECL(0x54a1d0, 0xb4);
        if (o != 0) {
            v = CALL_THIS(0x44f630, o, local14, local10p);
        } else {
            v = 0;
        }
        lst = GAME_VAR(uint32_t, 0x5f3280) + 0x1328;
        CALL_THIS(0x40c3b0, tmpp, 0, 0);
        CALL_THIS(FIELD(uint32_t, tmp[0], 4), tmpp);
        if (v != 0) {
            tmp[1] = v;
            tmp[3] = tmpp;
            tmp[2] = tmpp;
        }
        CALL_THIS(0x40c3e0, lst, FIELD(uint32_t, lst, 8), tmpp);
        CALL_THIS(0x40c240, tmpp);
    }

    {
        uint32_t ecx = GAME_VAR(uint32_t, 0x5f3280) + 0x3c;
        CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, ecx, 0), 0x24), ecx, local14);
    }
    {
        uint32_t c = GAME_VAR(uint32_t, 0xa558ac);
        c ^= ((c + 1) ^ c) & 0x7fu;
        GAME_VAR(uint32_t, 0xa558ac) = c;
    }
}
