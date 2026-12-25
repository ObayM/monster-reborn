#include "../decomp.h"

/* destructor-like teardown: drops a refcounted string at +0x9c, resets the vtable at +0x1c, destroys the 8-byte element vector at +0x7c, then runs the base cleanup */
GAME_FN(0x451d20, THISCALL, uint32_t, DuelEndEffect_Destruct, (uint32_t self)) {
    uint32_t sub = self + 0x1c;
    uint32_t p = FIELD(uint32_t, self, 0x9c);
    uint32_t begin, end, it, stop;

    if (p != 0) {
        uint8_t c = FIELD(uint8_t, p - 1, 0);
        if (c == 0 || c == 0xff) {
            CALL(Mem_Free, p - 1);
        } else {
            c--;
            FIELD(uint8_t, p - 1, 0) = c;
        }
    }
    FIELD(uint32_t, sub, 0x80) = 0;
    FIELD(uint32_t, sub, 0x84) = 0;
    FIELD(uint32_t, sub, 0x88) = 0;
    FIELD(uint32_t, sub, 0) = ADDR(ImageList_Vtable);
    CALL_THIS(GAME_VAR(uint32_t, ADDR(ImageList_Vtable) + 0x14), sub, 0x7fffffff);

    begin = FIELD(uint32_t, sub, 0x60);
    end = FIELD(uint32_t, sub, 0x64);
    /* begin is unchanged; first loop is dead (compares end to itself) */
    it = begin;
    stop = FIELD(uint32_t, sub, 0x64);
    (void)end;
    while (it != stop) {
        CALL(OwnedPtr_Delete, it, 0);
        it += 8;
    }
    FIELD(uint32_t, sub, 0x64) = begin;

    it = FIELD(uint32_t, sub, 0x60);
    while (it != begin) {
        CALL(OwnedPtr_Delete, it, 0);
        it += 8;
    }
    CALL(Mem_Free, FIELD(uint32_t, sub, 0x60));
    FIELD(uint32_t, sub, 0x60) = 0;
    FIELD(uint32_t, sub, 0x64) = 0;
    FIELD(uint32_t, sub, 0x68) = 0;
    CALL(AssetList_Destruct, sub);
    return CALL(ScreenObject_Destruct, self);
}
