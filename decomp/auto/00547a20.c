#include "../decomp.h"

/* creates the handler object for the type at +0x20c, replaces the old one at +0x214, then calls its vtable[0x20] */
GAME_FN(0x547a20, THISCALL, int32_t, sub_547a20, (uint8_t *self)) {
    int32_t type = FIELD(int32_t, self, 0x20c);
    uint32_t obj;
    uint32_t mem;
    uint8_t flag;
    uint32_t old;
    uint32_t cur;
    uint32_t r;

    if (type == 0x13) {
        return 2;
    }
    if (type >= 0 && type <= 2) {
        mem = CALL_CDECL(0x54a1d0, 0x228);
        if (mem != 0) {
            obj = CALL_THIS(0x547bf0, mem, FIELD(uint32_t, self, 0x20c), FIELD(uint32_t, self, 0x208));
        } else {
            obj = 0;
        }
    } else if (type >= 3 && type <= 0x12) {
        mem = CALL_CDECL(0x54a1d0, 0x4a4);
        if (mem != 0) {
            obj = CALL_THIS(0x548390, mem, FIELD(uint32_t, self, 0x20c), FIELD(uint32_t, self, 0x208));
        } else {
            obj = 0;
        }
    } else {
        return 1;
    }

    flag = FIELD(uint8_t, self, 0x210);
    FIELD(uint8_t, self, 0x210) = 0;
    if (flag != 0) {
        old = FIELD(uint32_t, self, 0x214);
        FIELD(uint32_t, self, 0x214) = 0;
        if (old != 0) {
            CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, old, 0), 0x24), old, 1);
        }
    } else {
        FIELD(uint32_t, self, 0x214) = 0;
    }
    if (obj != 0) {
        FIELD(uint32_t, self, 0x214) = obj;
        FIELD(uint8_t, self, 0x210) = 1;
    }
    cur = FIELD(uint32_t, self, 0x214);
    r = CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, cur, 0), 0x20), cur);
    return ((r & 0xff) != 0) ? 0 : 2;
}
