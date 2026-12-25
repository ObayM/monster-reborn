#include "../decomp.h"

/* polls active object list, updates tile state and queues a shared ref object */
static uint32_t sub_408730_inc7(void) {
    uint32_t v = GAME_VAR(uint32_t, Command_State);
    v ^= (((v + 1u) ^ v) & 0x7fu);
    GAME_VAR(uint32_t, Command_State) = v;
    return v;
}

static uint32_t sub_408730_clr14(void) {
    uint32_t v = GAME_VAR(uint32_t, Command_State);
    v &= 0xffffbfffu;
    GAME_VAR(uint32_t, Command_State) = v;
    return v;
}

GAME_FN(0x408730, CDECLCALL, uint32_t, sub_408730, (void)) {
    uint32_t a0, side, slot, hi, P, p, obj, vt, r;
    uint32_t idx, setv, group, rem, tablebyte;
    uint32_t c, x, ax, d, e, mem, objref, P2, pos, next, selfRef;
    uint8_t bl, dl;
    uint16_t l0;
    uint8_t *base;

    base = (uint8_t *)guest_frame();

    a0 = GAME_VAR(uint32_t, Event_Current);
    side = (a0 & 0xffffu) >> 15;
    slot = (uint32_t)GAME_VAR(uint16_t, Event_Arg1);
    hi = (uint32_t)GAME_VAR(uint16_t, Event_Arg3);
    FIELD(uint32_t, base, 0x14) = hi;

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

    if ((GAME_VAR(uint32_t, Command_State) & 0x7fu) != 0 ||
        (int32_t)slot > 10) {
        return sub_408730_clr14();
    }

    idx = slot * 0x90u + side * 0xd44u;
    if ((FIELD(uint32_t, Place_Card, idx) & 0xfffu) == 0) {
        return sub_408730_clr14();
    }

    setv = GAME_VAR(uint32_t, Event_Arg2) & 0xffffu;
    CALL(Place_SetFlag, side, slot, 5, setv);

    if ((uint16_t)GAME_VAR(uint32_t, Event_Arg2) == 0) {
        return sub_408730_inc7();
    }
    if (FIELD(uint32_t, base, 0x14) != 0) {
        return sub_408730_inc7();
    }

    l0 = ORIG_STACK(uint16_t, 0x10);
    bl = (uint8_t)(side ^ (uint32_t)(l0 & 0xffu));
    bl &= 1;
    l0 = (uint16_t)(l0 ^ (uint16_t)(uint32_t)bl);
    FIELD(uint16_t, base, 0x10) = l0;

    if ((int32_t)slot >= 10) {
        group = 10;
    } else {
        group = (slot / 5u) * 5u;
    }

    c = FIELD(uint32_t, base, 0x10);
    c = (c & 0xffc1u) | ((group & 0x1fu) << 1);
    FIELD(uint16_t, base, 0x10) = (uint16_t)c;

    if ((int32_t)slot >= 10) {
        rem = 0;
    } else {
        rem = slot % 5u;
    }

    tablebyte = (uint32_t)FIELD(uint8_t, Place_Flags, idx);
    x = (((tablebyte << 8) | (rem & 0xffu)) << 6) |
        ((uint32_t)FIELD(uint8_t, base, 0x10) & 0x3fu);
    FIELD(uint16_t, base, 0x10) = (uint16_t)x;

    x = FIELD(uint32_t, base, 0x14);
    c = FIELD(uint32_t, base, 0x10);
    bl = (uint8_t)(c & 0xffu);
    x ^= c;
    x &= 0x7ffeu;
    x ^= c;
    ax = (uint16_t)x;
    FIELD(uint16_t, base, 0x14) = ax;

    d = FIELD(uint32_t, base, 0x14);
    d ^= c;
    d &= 0x4000u;
    ax ^= (uint16_t)d;
    FIELD(uint16_t, base, 0x14) = ax;

    dl = (uint8_t)FIELD(uint16_t, base, 0x14);
    dl ^= bl;
    d = (uint32_t)dl & 0x3eu;
    ax ^= (uint16_t)d;
    FIELD(uint16_t, base, 0x14) = ax;

    e = FIELD(uint32_t, base, 0x14);
    e ^= c;
    e &= 0x3fc0u;
    ax ^= (uint16_t)e;
    FIELD(uint16_t, base, 0x14) = ax;

    mem = CALL(new_54a1d0, 0xa4);
    if (mem == 0) {
        objref = 0;
    } else {
        objref = CALL(Ctor_452f20, mem, (uint32_t)(base + 0x14));
    }

    P2 = GAME_VAR(uint32_t, 0x5f3280);
    FIELD(uint32_t, base, 0x1c) = 0;
    FIELD(uint32_t, base, 0x18) = 0x5da438;
    FIELD(uint32_t, base, 0x24) = 0;
    FIELD(uint32_t, base, 0x20) = 0;

    CALL_THIS(GAME_VAR(uint32_t, 0x5da43c), (uint32_t)(base + 0x18));

    if (objref != 0) {
        selfRef = (uint32_t)(base + 0x18);
        FIELD(uint32_t, base, 0x1c) = objref;
        FIELD(uint32_t, base, 0x24) = selfRef;
        FIELD(uint32_t, base, 0x20) = selfRef;
    }

    pos = FIELD(uint32_t, P2, 0x1330);
    CALL(Vector_InsertN_40c570, P2 + 0x1328, pos, 1, (uint32_t)(base + 0x18));

    next = FIELD(uint32_t, base, 0x20);
    FIELD(uint32_t, base, 0x18) = 0x5da438;

    if (next == 0) {
        return sub_408730_inc7();
    }

    selfRef = (uint32_t)(base + 0x18);
    if (next == selfRef) {
        obj = FIELD(uint32_t, base, 0x1c);
        if (obj == 0) {
            return sub_408730_inc7();
        }
        vt = FIELD(uint32_t, obj, 0);
        CALL_THIS(FIELD(uint32_t, vt, 0), obj, 1);
        return sub_408730_inc7();
    }

    d = FIELD(uint32_t, base, 0x24);
    FIELD(uint32_t, next, 0xc) = d;
    e = FIELD(uint32_t, base, 0x24);
    next = FIELD(uint32_t, base, 0x20);
    FIELD(uint32_t, e, 0x8) = next;

    return sub_408730_inc7();
}
