#include "../decomp.h"

/* polls the ref vector for a pending object, possibly creating and appending one first */
typedef struct SharedRef SharedRef;
struct SharedRef {
    uint32_t vtbl;   /* 0x00 */
    uint32_t obj;    /* 0x04 */
    uint32_t next;   /* 0x08 */
    uint32_t prev;   /* 0x0c */
};
_Static_assert(offsetof(SharedRef, vtbl) == 0x00, "SharedRef.vtbl");
_Static_assert(offsetof(SharedRef, obj) == 0x04, "SharedRef.obj");
_Static_assert(offsetof(SharedRef, next) == 0x08, "SharedRef.next");
_Static_assert(offsetof(SharedRef, prev) == 0x0c, "SharedRef.prev");

GAME_FN(0x40a900, CDECLCALL, void, sub_40a900, (void)) {
    uint8_t *frame = (uint8_t *)guest_frame();
    uint32_t flag;
    uint32_t notw;
    uint32_t cur;
    uint32_t base2, e, endp, out;

    flag = (GAME_VAR(uint16_t, Event_Arg1) == 0) ? 1u : 0u;
    notw = ~(GAME_VAR(uint32_t, Event_Arg2) & 0xffffu);
    cur = GAME_VAR(uint32_t, Command_State);

    if ((cur & 0x7fu) == 0) {
        uint32_t newv, w0, b2, edx, alloc, res, base, vfn, vec, pos;
        uint32_t key_addr, ref_addr;
        volatile SharedRef *s;

        newv = cur ^ (((cur + 1) ^ cur) & 0x7fu);
        GAME_VAR(uint32_t, Command_State) = newv;

        w0 = GAME_VAR(uint16_t, Event_Current);
        b2 = GAME_VAR(uint8_t, Event_Arg3) & 0x1fu;
        edx = (0xc000u | b2) << 1;
        edx |= w0 >> 15;
        *(volatile uint16_t *)(frame + 0x8) = (uint16_t)edx;

        key_addr = (uint32_t)(uintptr_t)(frame + 0x8);
        alloc = CALL(new_54a1d0, 0x134u);
        if (alloc != 0) {
            res = CALL(sub_4571d0, alloc, key_addr, notw, flag, 3u);
        } else {
            res = 0;
        }

        base = GAME_VAR(uint32_t, 0x5f3280);
        ref_addr = (uint32_t)(uintptr_t)(frame + 0xc);
        s = (volatile SharedRef *)(frame + 0xc);
        s->obj = 0;
        s->vtbl = 0x5da438u;
        s->prev = 0;
        s->next = 0;
        vfn = GAME_VAR(uint32_t, 0x5da43c);
        CALL_THIS(vfn, ref_addr);
        if (res != 0) {
            s->obj = res;
            s->next = ref_addr;
            s->prev = ref_addr;
        }
        vec = base + 0x1328u;
        pos = *(uint32_t *)(vec + 8u);
        CALL(Vec16_Insert_40c3e0, vec, pos, ref_addr);
        s->vtbl = 0x5da438u;
        CALL(SharedRef_Release, ref_addr);
    }

    base2 = GAME_VAR(uint32_t, 0x5f3280);
    e = *(uint32_t *)(base2 + 0x132cu);
    endp = *(uint32_t *)(base2 + 0x1330u);
    if (e != endp) {
        for (;;) {
            uint32_t obj, vt, fn, r;
            obj = *(uint32_t *)(e + 4u);
            vt = *(uint32_t *)obj;
            fn = *(uint32_t *)(vt + 4u);
            r = CALL_THIS(fn, obj);
            if ((r & 0xffu) != 0) {
                return;
            }
            e += 0x10u;
            endp = *(uint32_t *)(base2 + 0x1330u);
            if (e == endp) break;
        }
    }
    out = GAME_VAR(uint32_t, Command_State) & ~0x4000u;
    GAME_VAR(uint32_t, Command_State) = out;
}
