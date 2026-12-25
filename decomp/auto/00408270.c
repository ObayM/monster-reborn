#include "../decomp.h"

typedef struct SharedRef16 SharedRef16;
struct SharedRef16 {
    uint32_t vtbl;     /* 0x00 */
    uint32_t obj;      /* 0x04 */
    SharedRef16 *next; /* 0x08 */
    SharedRef16 *prev; /* 0x0c */
};
_Static_assert(offsetof(SharedRef16, obj) == 0x04 && offsetof(SharedRef16, next) == 0x08 &&
               offsetof(SharedRef16, prev) == 0x0c && sizeof(SharedRef16) == 0x10, "SharedRef16");

/* three-phase state machine: phase 0 does card setup, phase 1 spawns an object into the shared-ref vector, later phases poll it */
GAME_FN(0x408270, CDECLCALL, uint32_t, sub_408270, (void)) {
    uint32_t v = GAME_VAR(uint32_t, Event_Current);
    uint32_t uVar5 = (v & 0xffff) >> 15;
    uint32_t uVar4 = CALL(Card_FromKind, (v >> 16) & 0xffff) & 0xffff;
    uint32_t st = GAME_VAR(uint32_t, Command_State) & 0x7f;
    uint32_t vp, i, o, vt, r, p, newobj, s, vecbase, ptr2, endv;

    if (st == 0) {
        uint32_t id = CALL(Card_Kind, uVar4) & 0xffff;
        CALL(sub_403d40, uVar5, id);
        s = GAME_VAR(uint32_t, Command_State);
        s ^= ((s + 1) ^ s) & 0x7f;
        GAME_VAR(uint32_t, Command_State) = s;
        return s;
    }

    vp = GAME_VAR(uint32_t, 0x5f3280);

    if (st != 1) {
        i = *(uint32_t *)(vp + 0x132c);
        if (i != *(uint32_t *)(vp + 0x1330)) {
            do {
                o = *(uint32_t *)(i + 4);
                vt = *(uint32_t *)o;
                r = CALL_THIS(*(uint32_t *)(vt + 4), o);
                if ((uint8_t)r != 0) return r;
                i += 0x10;
            } while (i != *(uint32_t *)(vp + 0x1330));
        }
        s = GAME_VAR(uint32_t, Command_State) & ~0x4000u;
        GAME_VAR(uint32_t, Command_State) = s;
        return s;
    }

    i = *(uint32_t *)(vp + 0x132c);
    if (i != *(uint32_t *)(vp + 0x1330)) {
        do {
            o = *(uint32_t *)(i + 4);
            vt = *(uint32_t *)o;
            r = CALL_THIS(*(uint32_t *)(vt + 4), o);
            if ((uint8_t)r != 0) return r;
            i += 0x10;
        } while (i != *(uint32_t *)(vp + 0x1330));
    }

    p = CALL(new_54a1d0, 0xc4);
    if (p == 0) {
        newobj = 0;
    } else {
        uint32_t a5 = GAME_VAR(uint32_t, 0x5f25e0);
        uint32_t a4 = GAME_VAR(uint32_t, 0x5f25dc);
        uint32_t a3 = GAME_VAR(uint32_t, 0x5f25d8);
        newobj = CALL(sub_4520e0, p, uVar5, uVar4, a3, a4, a5);
    }

    ptr2 = GAME_VAR(uint32_t, 0x5f3280);
    vecbase = ptr2 + 0x1328;

    {
        SharedRef16 local;
        local.obj = 0;
        local.vtbl = 0x5da438;
        local.prev = 0;
        local.next = 0;

        CALL_FAST(GAME_VAR(uint32_t, 0x5da43c), (uint32_t)&local, ptr2);

        if (newobj != 0) {
            local.obj = newobj;
            local.prev = &local;
            local.next = &local;
        }

        endv = *(uint32_t *)(vecbase + 8);
        CALL(Vec16_Insert_40c3e0, vecbase, endv, (uint32_t)&local);

        local.vtbl = 0x5da438;
        CALL(SharedRef_Release, (uint32_t)&local);
    }

    s = GAME_VAR(uint32_t, Command_State);
    s ^= ((s + 1) ^ s) & 0x7f;
    GAME_VAR(uint32_t, Command_State) = s;
    return s;
}
