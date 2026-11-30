#include "../decomp.h"

/* constructor: initializes the object, bumps a global refcount (creating a shared singleton on first use), registers itself in a global tree and builds an embedded sub-object at +0x28 */
GAME_FN(0x55de50, THISCALL, uint32_t, sub_55de50, (uint32_t *self)) {
    uint32_t key;
    uint32_t outbuf[2];
    uint32_t *sub = self + 10;
    uint32_t old;
    uint32_t mem;
    uint32_t *p;

    FIELD(uint8_t, self, 8) = 0;
    self[3] = 0;
    self[4] = 0;
    self[5] = 0;
    sub[1] = 0;
    sub[0] = 0x5dbe40;
    sub[3] = 0;
    sub[2] = 0;
    self[0] = 0x5dcd08;
    old = GAME_VAR(uint32_t, 0x5f6d68);
    GAME_VAR(uint32_t, 0x5f6d68) = old + 1;
    if (old == 0) {
        if (GAME_VAR(uint8_t, 0x5f6d60) != 0) {
            uint32_t *q = (uint32_t *)CALL_THIS(0x40f060, 0x5f6d60);
            if (q != NULL) {
                CALL_THIS(((uint32_t *)*q)[1], q, 1);
            }
        } else {
            GAME_VAR(uint8_t, 0x5f6d60) = 0;
            GAME_VAR(uint32_t, 0x5f6d64) = 0;
        }
        mem = CALL_CDECL(0x54a1d0, 0x18);
        if (mem != 0) {
            mem = CALL_THIS(0x4a6a50, mem);
        }
        GAME_VAR(uint32_t, 0x5f6d64) = mem;
        GAME_VAR(uint8_t, 0x5f6d60) = 1;
    }
    self[1] = 0;
    self[6] = 0;
    self[8] = 0;
    key = (uint32_t)self;
    CALL_THIS(0x55f010, 0xa536f8, outbuf, &key);
    CALL_THIS(((uint32_t *)sub[0])[1], sub);
    p = (uint32_t *)CALL_CDECL(0x54a1d0, 4);
    if (p != NULL) {
        *p = 0x5dbe48;
    }
    sub[1] = (uint32_t)p;
    sub[3] = (uint32_t)sub;
    sub[2] = (uint32_t)sub;
    FIELD(uint8_t, self, 0x1c) = 0;
    return (uint32_t)self;
}
