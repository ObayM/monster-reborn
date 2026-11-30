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

    CALL_THIS(0x44dcd0, self);

    if (FIELD(uint8_t, (void *)self, 0x14) == 0 && FIELD(uint32_t, (void *)ebp, 0xc) == 0) {
        CALL_THIS(0x44dbc0, self);
        ebx = CALL_THIS(0x5c0000, self + 0x1300);
        CALL_CDECL(0x45c8b0);
        CALL_CDECL(0x45d040, FIELD(uint32_t, (void *)self, 0x1314));
        CALL_THIS(0x41e7b0, self + 0x47c);
        CALL_CDECL(0x45d170, edi, FIELD(uint32_t, (void *)self, 0x1314));
    } else if (FIELD(uint8_t, (void *)ebp, 4) == 1 && FIELD(uint32_t, (void *)ebp, 0xc) == 0x100) {
        ebx = CALL_THIS(0x5c0000, self + 0x1300);
        CALL_CDECL(0x45d040, 2);
        CALL_CDECL(0x45d170, edi, 2);
    }

    CALL_THIS(0x486290, ebp, edi);

    if (ebx != 0) {
        m = GAME_VAR(uint32_t, 0x5f3294);
        if (m - 3 <= 4) {
            if (m == 4 || m == 5 || m == 7 || m == 6) {
                owner = FIELD(uint32_t, (void *)self, 0xc);
                obj = CALL_THIS(0x411750, owner + 0x38c, 1);
                CALL_THIS(vt_44dd00(obj, 3), obj, edi, 0, 0, 0, 0, 0);
                CALL_THIS(0x55d4f0, FIELD(uint32_t, (void *)self, 0xc) + 0x38c, 0x2a, 0x10, 0, 0x100);
                p = FIELD(uint32_t, (void *)self, 4);
                return CALL_THIS(vt_44dd00(p, 0), p, (m == 6) ? 9 : 2);
            }
            /* m == 3 */
            if (CALL_CDECL(0x5bdac0) != 0) {
                owner = FIELD(uint32_t, (void *)self, 0xc);
                obj = CALL_THIS(0x411750, owner + 0x38c, 1);
                CALL_THIS(vt_44dd00(obj, 3), obj, edi, 0, 0, 0, 0, 0);
                owner = FIELD(uint32_t, (void *)self, 0xc);
                obj = CALL_THIS(0x411750, owner + 0x38c, 2);
                CALL_THIS(vt_44dd00(obj, 3), obj, edi, 0, 0, 0, 0, 0);
                edi = FIELD(uint32_t, (void *)self, 0xc) + 0x38c;
                if (FIELD(uint32_t, (void *)edi, 0x28) == 0) {
                    uint32_t r = CALL_CDECL(0x54d760);
                    CALL_THIS(0x544120, edi + 0x24, r);
                    p = FIELD(uint32_t, (void *)edi, 0x28);
                    CALL_THIS(vt_44dd00(p, 0x1a), p, 0x320, 0x258, 0);
                    FIELD(uint8_t, (void *)FIELD(uint32_t, (void *)edi, 0x28), 0x7a) = 1;
                }
                p = FIELD(uint32_t, (void *)edi, 0x28);
                CALL_THIS(0x4f64e0, p, 0x80, 0);
                CALL_THIS(0x55d4f0, FIELD(uint32_t, (void *)self, 0xc) + 0x38c, 0x2a, 0x10, 0, 0x100);
            }
            CALL_CDECL(0x444230);
        }
        p = FIELD(uint32_t, (void *)self, 4);
        return CALL_THIS(vt_44dd00(p, 0), p, 4);
    }

    if (GAME_VAR(uint32_t, 0x5f3294) == 4 &&
        (CALL_THIS(0x5664a0, GAME_VAR(uint32_t, 0x5f33bc), 0) & 0xff) != 0) {
        owner = FIELD(uint32_t, (void *)self, 0xc);
        obj = CALL_THIS(0x411750, owner + 0x38c, 1);
        CALL_THIS(vt_44dd00(obj, 3), obj, edi, 0, 0, 0, 0, 0);
    } else {
        if (CALL_CDECL(0x44b990) == 0) return 0;
        if (FIELD(uint32_t, (void *)GAME_VAR(uint32_t, 0x5f33bc), 0x9f8) != 0) {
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
            uint32_t r = CALL_CDECL(0x54d760);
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
    CALL_THIS(0x55d4f0, FIELD(uint32_t, (void *)self, 0xc) + 0x38c, 0x2a, 0x10, 0, 0x100);
    p = FIELD(uint32_t, (void *)self, 4);
    CALL_THIS(vt_44dd00(p, 0), p, 2);
    return CALL_CDECL(0x5c0430, 0);
}
