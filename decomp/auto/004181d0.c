#include "../decomp.h"

/* runs a list of handlers; if none claims it, sets up the display object, draws, then calls this->field4's vtable[0] */
GAME_FN(0x4181d0, THISCALL, void, BustUpScreen_Draw, (uint32_t self, uint32_t arg)) {
    uint32_t it, base, sub, obj, newobj;

    CALL(ScreenObject_UpdateAll, 3);
    CALL(ScreenObject_DrawAll, arg, 3);

    it = FIELD(uint32_t, self, 0x18);
    if (it != FIELD(uint32_t, self, 0x1c)) {
        do {
            uint32_t o = FIELD(uint32_t, it, 4);
            uint32_t vt = FIELD(uint32_t, o, 0);
            if ((CALL_THIS(FIELD(uint32_t, vt, 4), o) & 0xff) != 0)
                return;
            it += 0x10;
        } while (it != FIELD(uint32_t, self, 0x1c));
    }

    base = FIELD(uint32_t, self, 0xc) + 0x38c;
    if (FIELD(uint32_t, base, 0x18) == 0) {
        sub = base + 0x14;
        newobj = CALL(Surface_MakeNew);
        CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, sub, 0), 4), sub);
        if (newobj != 0) {
            FIELD(uint32_t, sub, 4) = newobj;
            FIELD(uint32_t, sub, 0xc) = sub;
            FIELD(uint32_t, sub, 8) = sub;
        }
        obj = FIELD(uint32_t, base, 0x18);
        CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, obj, 0), 0x68), obj, 0x320, 0x258, 0);
        FIELD(uint8_t, FIELD(uint32_t, base, 0x18), 0x7a) = 1;
    }

    obj = FIELD(uint32_t, base, 0x18);
    CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, obj, 0), 0xc), obj, arg, 0, 0, 0, 0, 0);

    CALL(Transition_Start, FIELD(uint32_t, self, 0xc) + 0x38c, 0x4b, 0x10, 0, 0x100);

    obj = FIELD(uint32_t, self, 4);
    CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, obj, 0), 0), obj, BustUpScreen_NextScene);
}
