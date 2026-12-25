#include "../decomp.h"

static uint32_t vt_44dd00(uint32_t obj, int idx) {
    return *(uint32_t *)(*(uint32_t *)obj + idx * 4);
}

/* per-frame update/draw for a game screen object; dispatches on global mode and calls the owner's state-change virtual */
GAME_FN(0x44dd00, THISCALL, uint32_t, sub_44dd00, (uint32_t self, uint32_t arg)) {
    uint32_t ebx = 0;
    uint32_t edi = arg;
    uint32_t ebp = self + 0x10;
    uint32_t owner, obj, p, m;

    CALL(sub_44dcd0, self);

    if (FIELD(uint8_t, (void *)self, 0x14) == 0 && FIELD(uint32_t, (void *)ebp, 0xc) == 0) {
        CALL(sub_44dbc0, self);
        ebx = CALL_THIS(AT_sub_5c0000, self + 0x1300);
        CALL(sub_45c8b0);
        CALL(Objects_DispatchByMask, FIELD(uint32_t, (void *)self, 0x1314));
        CALL(sub_41e7b0, self + 0x47c);
        CALL(ObjList_DispatchMasked, edi, FIELD(uint32_t, (void *)self, 0x1314));
    } else if (FIELD(uint8_t, (void *)ebp, 4) == 1 && FIELD(uint32_t, (void *)ebp, 0xc) == 0x100) {
        ebx = CALL_THIS(AT_sub_5c0000, self + 0x1300);
        CALL(Objects_DispatchByMask, 2);
        CALL(ObjList_DispatchMasked, edi, 2);
    }

    CALL(Transition_Update, ebp, edi);

    if (ebx != 0) {
        m = GAME_VAR(uint32_t, Duel_Mode);
        if (m - 3 <= 4) {
            if (m == 4 || m == 5 || m == 7 || m == 6) {
                owner = FIELD(uint32_t, (void *)self, 0xc);
                obj = CALL(sub_411750, owner + 0x38c, 1);
                CALL_THIS(vt_44dd00(obj, 3), obj, edi, 0, 0, 0, 0, 0);
                CALL(sub_55d4f0, FIELD(uint32_t, (void *)self, 0xc) + 0x38c, 0x2a, 0x10, 0, 0x100);
                p = FIELD(uint32_t, (void *)self, 4);
                return CALL_THIS(vt_44dd00(p, 0), p, (m == 6) ? 9 : 2);
            }
            /* m == 3 */
            if (CALL(Net_IsLost) != 0) {
                owner = FIELD(uint32_t, (void *)self, 0xc);
                obj = CALL(sub_411750, owner + 0x38c, 1);
                CALL_THIS(vt_44dd00(obj, 3), obj, edi, 0, 0, 0, 0, 0);
                owner = FIELD(uint32_t, (void *)self, 0xc);
                obj = CALL(sub_411750, owner + 0x38c, 2);
                CALL_THIS(vt_44dd00(obj, 3), obj, edi, 0, 0, 0, 0, 0);
                edi = FIELD(uint32_t, (void *)self, 0xc) + 0x38c;
                if (FIELD(uint32_t, (void *)edi, 0x28) == 0) {
                    uint32_t r = CALL(sub_54d760);
                    CALL(SharedRef_Set, edi + 0x24, r);
                    p = FIELD(uint32_t, (void *)edi, 0x28);
                    CALL_THIS(vt_44dd00(p, 0x1a), p, 0x320, 0x258, 0);
                    FIELD(uint8_t, (void *)FIELD(uint32_t, (void *)edi, 0x28), 0x7a) = 1;
                }
                p = FIELD(uint32_t, (void *)edi, 0x28);
                CALL(sub_4f64e0, p, 0x80, 0);
                CALL(sub_55d4f0, FIELD(uint32_t, (void *)self, 0xc) + 0x38c, 0x2a, 0x10, 0, 0x100);
            }
            CALL(sub_444230);
        }
        p = FIELD(uint32_t, (void *)self, 4);
        return CALL_THIS(vt_44dd00(p, 0), p, 4);
    }

    if (GAME_VAR(uint32_t, Duel_Mode) == 4 &&
        (CALL(Keys_IsPressed, GAME_VAR(uint32_t, Keys_Object), 0) & 0xff) != 0) {
        owner = FIELD(uint32_t, (void *)self, 0xc);
        obj = CALL(sub_411750, owner + 0x38c, 1);
        CALL_THIS(vt_44dd00(obj, 3), obj, edi, 0, 0, 0, 0, 0);
    } else {
        if (CALL(GameMode_Is5Or7) == 0) return 0;
        if (FIELD(uint32_t, (void *)GAME_VAR(uint32_t, Keys_Object), 0x9f8) != 0) {
            uint32_t o = GAME_VAR(uint32_t, 0x5f33e0);
            if ((CALL_THIS(vt_44dd00(o, 0xb), o) & 0xff) == 0) {
                uint32_t r2;
                o = GAME_VAR(uint32_t, 0x5f33e0);
                r2 = CALL_THIS(vt_44dd00(o, 0xa), o);
                if ((r2 & 0xff) == 0) return r2;
            }
        }
        ebp = FIELD(uint32_t, (void *)self, 0xc) + 0x38c;
        if (FIELD(uint32_t, (void *)ebp, 0x18) == 0) {
            uint32_t r = CALL(sub_54d760);
            uint32_t sub = ebp + 0x14;
            CALL_THIS(vt_44dd00(sub, 1), sub);
            if (r != 0) {
                FIELD(uint32_t, (void *)sub, 4) = r;
                FIELD(uint32_t, (void *)sub, 0xc) = sub;
                FIELD(uint32_t, (void *)sub, 8) = sub;
            }
            p = FIELD(uint32_t, (void *)ebp, 0x18);
            CALL_THIS(vt_44dd00(p, 0x1a), p, 0x320, 0x258, 0);
            FIELD(uint8_t, (void *)FIELD(uint32_t, (void *)ebp, 0x18), 0x7a) = 1;
        }
        p = FIELD(uint32_t, (void *)ebp, 0x18);
        CALL_THIS(vt_44dd00(p, 3), p, edi, 0, 0, 0, 0, 0);
    }
    CALL(sub_55d4f0, FIELD(uint32_t, (void *)self, 0xc) + 0x38c, 0x2a, 0x10, 0, 0x100);
    p = FIELD(uint32_t, (void *)self, 4);
    CALL_THIS(vt_44dd00(p, 0), p, 2);
    return CALL(sub_5c0430, 0);
}
