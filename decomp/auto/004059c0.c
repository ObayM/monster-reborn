#include "../decomp.h"

typedef struct SRef_4059c0 SRef_4059c0;
struct SRef_4059c0 {
    uint32_t vtbl;       /* 0x00 */
    uint32_t obj;        /* 0x04 */
    SRef_4059c0 *next;   /* 0x08 */
    SRef_4059c0 *prev;   /* 0x0c */
};
_Static_assert(offsetof(SRef_4059c0, vtbl) == 0 && offsetof(SRef_4059c0, obj) == 4 &&
               offsetof(SRef_4059c0, next) == 8 && offsetof(SRef_4059c0, prev) == 0xc, "SRef_4059c0");

/* per-frame state machine step driven by the low 7 bits of the state word at Command_State */
GAME_FN(0x4059c0, CDECLCALL, void, sub_4059c0, (void)) {
    uint32_t a = (GAME_VAR(uint32_t, Event_Current) & 0xffff) >> 15;
    uint32_t v = CALL(Card_FromKind, (a << 16) | (uint32_t)GAME_VAR(uint16_t, Event_Arg1));
    uint32_t dw = GAME_VAR(uint32_t, Event_Arg2);
    uint32_t b0 = dw & 0xff;
    uint32_t b1 = (dw >> 8) & 0xff;
    uint32_t b2 = (dw >> 16) & 0xff;
    uint32_t b3 = (dw >> 24) & 0xff;
    uint32_t state = GAME_VAR(uint32_t, Command_State);
    uint32_t aa = a & 1;

    switch (state & 0x7f) {
    case 1: {
        uint32_t idx = b0 + aa * 0x351;
        uint32_t l18, t, dl;
        uint16_t l26, w;
        CALL(Card_Copy, 0xa558b0, Player_Hand + idx * 4);
        t = ((b0 | (b2 << 9)) << 6) | aa;
        t |= 0x16;
        w = (uint16_t)t;
        l18 = w;
        dl = (b3 & 1) | ((b2 << 1) & 0xff);
        l26 = (uint16_t)((((dl << 8) | b1) << 6) | aa);
        CALL(Card_TakeAway, (uint32_t)(w & 1), (uint32_t)((w >> 1) & 0x1f), (uint32_t)((w >> 6) & 0xff));
        CALL(Place_PutMonster, a, b1, 0xa558b0, b3, b2);
        CALL(Command_ShowCardMove, v, (uint32_t)&l18, (uint32_t)&l26);
        if (b2 != 0) {
            CALL(Place_SetFlag, a, b1, 1, 1);
        }
        state = GAME_VAR(uint32_t, Command_State);
        GAME_VAR(uint32_t, Command_State) = state ^ (((state + 1) ^ state) & 0x7f);
        return;
    }
    case 2:
        if (b2 == 0) {
            uint32_t l14 = (uint16_t)(((((b3 & 1) << 8) | b1) << 6) | aa);
            uint32_t r = CALL(new_54a1d0, 0x144);
            uint32_t esi;
            uint32_t g;
            SRef_4059c0 o;
            if (r != 0) {
                esi = CALL(DuelEffect_Ctor, r, v & 0xffff, (uint32_t)&l14);
            } else {
                esi = 0;
            }
            g = GAME_VAR(uint32_t, 0x5f3280);
            o.obj = 0;
            o.vtbl = 0x5da438;
            o.prev = 0;
            o.next = 0;
            CALL_THIS(GAME_VAR(uint32_t, 0x5da43c), (uint32_t)&o);
            if (esi != 0) {
                o.obj = esi;
                o.prev = &o;
                o.next = &o;
            }
            CALL(Vec16_Insert_40c3e0, g + 0x1328, FIELD(uint32_t, g + 0x1328, 8), (uint32_t)&o);
            o.vtbl = 0x5da438;
            CALL(SharedRef_Release, (uint32_t)&o);
            state = GAME_VAR(uint32_t, Command_State);
        }
        GAME_VAR(uint32_t, Command_State) = state ^ (((state + 1) ^ state) & 0x7f);
        return;
    case 0:
        GAME_VAR(uint32_t, Command_State) = state ^ (((state + 1) ^ state) & 0x7f);
        return;
    case 3: {
        uint32_t g = GAME_VAR(uint32_t, 0x5f3280);
        uint32_t it = FIELD(uint32_t, g, 0x132c);
        while (it != FIELD(uint32_t, g, 0x1330)) {
            uint32_t obj = FIELD(uint32_t, it, 4);
            uint32_t vt = FIELD(uint32_t, obj, 0);
            uint32_t r = CALL_THIS(FIELD(uint32_t, vt, 4), obj);
            if ((r & 0xff) != 0) {
                return;
            }
            it += 0x10;
        }
        state = GAME_VAR(uint32_t, Command_State);
        GAME_VAR(uint32_t, Command_State) = state & 0xffffbfff;
        return;
    }
    default:
        return;
    }
}
