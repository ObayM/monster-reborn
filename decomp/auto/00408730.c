#include "../decomp.h"

/* polls active object list, checks a side/slot tile flag, raises event 5 and queues a shared ref object */
typedef struct SharedRef SharedRef;
struct SharedRef {
    uint32_t vtbl; /* 0x00 */
    uint32_t obj;  /* 0x04 */
    uint32_t next; /* 0x08 */
    uint32_t prev; /* 0x0c */
};
_Static_assert(offsetof(SharedRef, obj) == 4 &&
               offsetof(SharedRef, next) == 8 &&
               offsetof(SharedRef, prev) == 0xc, "SharedRef");

static uint32_t sub_408730_inc7(void) {
    uint32_t v = GAME_VAR(uint32_t, 0xa558ac);
    v ^= (((v + 1) ^ v) & 0x7f);
    GAME_VAR(uint32_t, 0xa558ac) = v;
    return v;
}

static uint32_t sub_408730_clr14(void) {
    uint32_t v = GAME_VAR(uint32_t, 0xa558ac);
    v &= 0xffffbfffu;
    GAME_VAR(uint32_t, 0xa558ac) = v;
    return v;
}

GAME_FN(0x408730, CDECLCALL, uint32_t, sub_408730, (void)) {
    uint32_t a0, b, slot, hi, P, p, obj, vt, r;
    uint32_t edi, setv, group, rem, bytev, w, packed;
    uint32_t mem, objref, P2, pos, next_val, prv, nxt, o, vt2;
    SharedRef ref;

    a0 = GAME_VAR(uint32_t, 0xa550a0);
    b = (a0 >> 15) & 1;
    slot = (a0 >> 16) & 0xffff;
    hi = (uint32_t)GAME_VAR(uint16_t, 0xa550a6);

    P = GAME_VAR(uint32_t, 0x5f3280);
    p = FIELD(uint32_t, P, 0x132c);
    if (p != FIELD(uint32_t, P, 0x1330)) {
        do {
            obj = FIELD(uint32_t, p, 4);
            vt = FIELD(uint32_t, obj, 0);
            r = CALL_THIS(FIELD(uint32_t, vt, 4), obj);
            if ((uint8_t)r != 0) {
                return r;
            }
            p += 0x10;
        } while (p != FIELD(uint32_t, P, 0x1330));
    }

    if (((GAME_VAR(uint32_t, 0xa558ac) & 0x7f) != 0) || ((int32_t)slot > 10)) {
        return sub_408730_clr14();
    }

    edi = slot * 0x90 + b * 0xd44;
    if ((FIELD(uint32_t, 0xa55d74, edi) & 0xfff) == 0) {
        return sub_408730_clr14();
    }

    setv = GAME_VAR(uint32_t, 0xa550a4) & 0xffff;
    CALL_CDECL(0x570710, b, slot, 5, setv);

    if (((uint16_t)GAME_VAR(uint32_t, 0xa550a4) == 0) || (hi != 0)) {
        return sub_408730_inc7();
    }

    group = (slot < 10) ? (slot / 5) * 5 : 10;
    rem = (slot < 10) ? (slot % 5) : 0;
    bytev = (uint32_t)FIELD(uint8_t, 0xa55d7a, edi);
    w = ((bytev << 14) | (rem << 6) | (b | ((group & 0x1f) << 1))) & 0xffff;
    packed = w;

    mem = CALL_CDECL(0x54a1d0, 0xa4);
    if (mem == 0) {
        objref = 0;
    } else {
        objref = CALL_THIS(0x452f20, mem, &packed);
    }

    P2 = GAME_VAR(uint32_t, 0x5f3280);
    ref.vtbl = 0x5da438;
    ref.obj = 0;
    ref.next = 0;
    ref.prev = 0;
    CALL_THIS(GAME_VAR(uint32_t, 0x5da43c), &ref);

    if (objref != 0) {
        ref.obj = objref;
        ref.prev = (uint32_t)&ref;
        ref.next = (uint32_t)&ref;
    }

    pos = FIELD(uint32_t, P2, 0x1330);
    CALL_THIS(0x40c570, P2 + 0x1328, pos, 1, &ref);

    next_val = ref.next;
    ref.vtbl = 0x5da438;
    if (next_val == 0) {
        return sub_408730_inc7();
    }
    if (next_val != (uint32_t)&ref) {
        prv = ref.prev;
        FIELD(uint32_t, next_val, 0xc) = prv;
        prv = ref.prev;
        nxt = ref.next;
        FIELD(uint32_t, prv, 0x8) = nxt;
        return sub_408730_inc7();
    }
    if (ref.obj == 0) {
        return sub_408730_inc7();
    }
    o = ref.obj;
    vt2 = FIELD(uint32_t, o, 0);
    CALL_THIS(FIELD(uint32_t, vt2, 0), o, 1);
    return sub_408730_inc7();
}
