#include "../decomp.h"

#define F_(t, p, o) FIELD(t, (char *)(uintptr_t)(p), o)
#define VC_(obj, off, ...) CALL_THIS(F_(uint32_t, F_(uint32_t, (obj), 0), (off)), (obj), __VA_ARGS__)

static uint32_t EnsureSurfSet_486290(uint32_t o, uint32_t refoff, uint32_t ptroff) {
    if (F_(uint32_t, o, ptroff) == 0) {
        uint32_t p = CALL(Surface_MakeNew);
        CALL(SharedRef_Set, o + refoff, p);
        uint32_t c = F_(uint32_t, o, ptroff);
        VC_(c, 0x68, 0x320, 0x258, 0);
        F_(uint8_t, F_(uint32_t, o, ptroff), 0x7a) = 1;
    }
    return F_(uint32_t, o, ptroff);
}

static uint32_t EnsureSurfInline_486290(uint32_t o, uint32_t refoff, uint32_t ptroff) {
    if (F_(uint32_t, o, ptroff) == 0) {
        uint32_t p = CALL(Surface_MakeNew);
        uint32_t ref = o + refoff;
        CALL_THIS(F_(uint32_t, F_(uint32_t, ref, 0), 4), ref);
        if (p != 0) {
            F_(uint32_t, ref, 4) = p;
            F_(uint32_t, ref, 0xc) = ref;
            F_(uint32_t, ref, 8) = ref;
        }
        uint32_t c = F_(uint32_t, o, ptroff);
        VC_(c, 0x68, 0x320, 0x258, 0);
        F_(uint8_t, F_(uint32_t, o, ptroff), 0x7a) = 1;
    }
    return F_(uint32_t, o, ptroff);
}

/* screen fade/transition step: draws into surfaces by mode and advances alpha at +0xc */
GAME_FN(0x486290, THISCALL, void, DuelTransition_Draw, (uint32_t self, uint32_t param)) {
    uint8_t b = F_(uint8_t, self, 5);
    int32_t a = F_(int32_t, self, 0xc);
    F_(uint8_t, self, 4) = b;
    uint32_t mode, o, s18, s28, p;
    int32_t step;

    if (b == 0) {
        if (a == 0x100) {
            mode = F_(uint32_t, self, 8);
            if (mode > 6) return;
            if (mode == 2 || mode == 3) {
                F_(uint32_t, self, 0xc) = 0;
                return;
            }
            p = CALL(Stage_GetLayer, F_(uint32_t, self, 0x24), 2);
            VC_(p, 0xc, param, 0, 0, 0, 0, 0);
            step = F_(int32_t, self, 0x10);
            F_(int32_t, self, 0xc) = F_(int32_t, self, 0xc) - (step - (step >> 31)) / 2 * 0 - ((step - (step >> 31)) >> 1);
            return;
        }
    } else if (a == 0) {
        mode = F_(uint32_t, self, 8);
        if (mode > 6) return;
        switch (mode) {
        case 0: case 1: case 4: case 5:
            o = F_(uint32_t, self, 0x24);
            EnsureSurfSet_486290(o, 0x14, 0x18);
            p = F_(uint32_t, o, 0x18);
            VC_(p, 0xc, param, 0, 0, 0, 0, 0);
            o = F_(uint32_t, self, 0x24);
            EnsureSurfSet_486290(o, 0x24, 0x28);
            p = F_(uint32_t, o, 0x28);
            VC_(p, 0xc, param, 0, 0, 0, 0, 0);
            if (F_(uint32_t, self, 8) != 1) {
                o = F_(uint32_t, self, 0x24);
                EnsureSurfInline_486290(o, 0x24, 0x28);
                CALL(Surface_FadeRect, F_(uint32_t, o, 0x28), 0x80, 0);
            }
            break;
        case 2: case 3:
            p = CALL(Stage_GetLayer, F_(uint32_t, self, 0x24), 2);
            VC_(p, 0xc, param, 0, 0, 0, 0, 0);
            if (F_(uint32_t, self, 8) == 2) {
                o = F_(uint32_t, self, 0x24);
                EnsureSurfInline_486290(o, 0x24, 0x28);
                CALL(Surface_FadeRect, F_(uint32_t, o, 0x28), 0x80, 0);
            }
            F_(uint32_t, self, 0xc) = 0x100;
            return;
        case 6: {
            p = CALL(Stage_GetLayer, F_(uint32_t, self, 0x24), 1);
            VC_(p, 0xc, param, 0, 0, 0, 0, 0);
            o = F_(uint32_t, self, 0x24);
            EnsureSurfSet_486290(o, 0x24, 0x28);
            p = F_(uint32_t, o, 0x28);
            VC_(p, 0xc, param, 0, 0, 0, 0, 0);
            if (F_(uint32_t, self, 8) != 1) {
                uint32_t e = F_(uint32_t, self, 0x28);
                uint32_t loc = 0;
                uint32_t q = F_(uint32_t, e, 0x50);
                VC_(q, 0, (uint32_t)&loc);
                VC_(e, 8, loc, 0xffffffff);
                F_(uint32_t, F_(uint32_t, e, 0x28), loc * 4) = 0;
                uint32_t tbl = F_(uint32_t, e, 0x60);
                uint32_t idx = loc;
                o = F_(uint32_t, self, 0x24);
                uint32_t val = F_(uint32_t, tbl, idx * 8 + 4);
                EnsureSurfInline_486290(o, 0x24, 0x28);
                p = F_(uint32_t, o, 0x28);
                VC_(p, 0x4c, val, 0, 0, 0, 0, 0);
                p = F_(uint32_t, self, 0x28);
                VC_(p, 0xc, 0);
            }
            break;
        }
        }
        step = F_(int32_t, self, 0x10);
        F_(int32_t, self, 0xc) = F_(int32_t, self, 0xc) + ((step - (step >> 31)) >> 1);
        return;
    }

    if ((int32_t)((uint32_t)b << 8) == F_(int32_t, self, 0xc)) return;

    o = F_(uint32_t, self, 0x24);
    EnsureSurfInline_486290(o, 0x14, 0x18);
    s18 = F_(uint32_t, o, 0x18);
    o = F_(uint32_t, self, 0x24);
    EnsureSurfSet_486290(o, 0x24, 0x28);
    s28 = F_(uint32_t, o, 0x28);

    mode = F_(uint32_t, self, 8);
    if (mode <= 6) {
        if (mode == 0 || mode == 1 || mode == 6) {
            CALL(Transition_DrawWipe, param, s28, s18, 0, 0, F_(uint32_t, self, 0xc));
        } else if (mode == 4) {
            VC_(param, 0xc, s28, 0, 0, 0, 0, 0);
            CALL(Transition_DrawCircle, param, s18, F_(uint32_t, self, 0x14), F_(uint32_t, self, 0x18),
                       F_(uint32_t, self, 0x1c), F_(uint32_t, self, 0xc));
        } else if (mode == 5) {
            VC_(param, 0xc, s28, 0, 0, 0, 0, 0);
            CALL(Transition_DrawScaled, param, s18, F_(uint32_t, self, 0x14), F_(uint32_t, self, 0x18),
                       F_(uint32_t, self, 0x1c), F_(uint32_t, self, 0x20), F_(uint32_t, self, 0xc));
        }
    }

    int32_t d = F_(int32_t, self, 0x10);
    if (F_(uint8_t, self, 4) == 0) d = -d;
    int32_t v = F_(int32_t, self, 0xc) + d;
    F_(int32_t, self, 0xc) = v;
    if (v >= 0x100) {
        mode = F_(uint32_t, self, 8);
        F_(int32_t, self, 0xc) = 0x100;
        if (mode == 4) {
            CALL(Transition_DrawCircle, s28, s18, F_(uint32_t, self, 0x14), F_(uint32_t, self, 0x18),
                       F_(uint32_t, self, 0x1c), 0x100);
            return;
        }
        if (mode == 5) {
            CALL(Transition_DrawScaled, s28, s18, F_(uint32_t, self, 0x14), F_(uint32_t, self, 0x18),
                       F_(uint32_t, self, 0x1c), F_(uint32_t, self, 0x20), 0x100);
            return;
        }
    } else if (v <= 0) {
        F_(int32_t, self, 0xc) = 0;
    }
}
