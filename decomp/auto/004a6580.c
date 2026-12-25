#include "../decomp.h"

/* constructor: sets vtables, lazily creates a shared singleton on first use, clears field 0x20c */
GAME_FN(0x4a6580, THISCALL, void *, sub_4a6580, (void *self)) {
    uint32_t old;
    uint8_t flag;
    uint32_t obj;
    uint32_t res;

    CALL(ZeroedObj_Ctor, self);
    FIELD(uint32_t, self, 0x208) = STR(0x5da5fc, "$<\\");
    FIELD(uint32_t, self, 0) = STR(0x5dc6ac, "`fJ");
    FIELD(uint32_t, self, 0x208) = STR(0x5dc6a8, " iJ");

    old = GAME_VAR(uint32_t, 0x5f6d50);
    GAME_VAR(uint32_t, 0x5f6d50) = old + 1;
    if (old == 0) {
        flag = GAME_VAR(uint8_t, 0x5f6d48);
        GAME_VAR(uint8_t, 0x5f6d48) = 0;
        if (flag != 0) {
            uint32_t prev = GAME_VAR(uint32_t, 0x5f6d4c);
            GAME_VAR(uint32_t, 0x5f6d4c) = 0;
            if (prev != 0) {
                CALL_THIS(*(uint32_t *)(*(uint32_t *)prev), prev, 1);
            }
        } else {
            GAME_VAR(uint32_t, 0x5f6d4c) = 0;
        }
        obj = CALL(new_54a1d0, 0x10);
        if (obj != 0) {
            res = CALL(sub_4a63c0, obj);
        } else {
            res = 0;
        }
        GAME_VAR(uint32_t, 0x5f6d4c) = res;
        GAME_VAR(uint8_t, 0x5f6d48) = 1;
    }
    FIELD(uint32_t, self, 0x20c) = 0;
    CALL(sub_4a6720, self);
    return self;
}
