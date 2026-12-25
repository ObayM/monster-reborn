#include "../decomp.h"

/* checks whether the string at this+0x20/len this+0x24 differs from a constant string; if so runs a virtual-call sequence, otherwise returns 2 */
GAME_FN(0x494980, THISCALL, uint32_t, MusicPlayer_Play, (uint8_t *self)) {
    const uint8_t *cs = (const uint8_t *)ADDR(String_Blank);
    uint32_t len = 0;
    while (cs[len]) len++;
    uint32_t n = FIELD(uint32_t, self, 0x24);
    uint32_t m = n < len ? n : len;
    const uint8_t *p = FIELD(const uint8_t *, self, 0x20);
    int diff = 0;
    uint32_t i;
    for (i = 0; i < m; i++) {
        if (p[i] != cs[i]) { diff = 1; break; }
    }
    if (!((diff != 0 || n != len) && FIELD(uint32_t, self, 0x24) != 0)) {
        return 2;
    }
    uint32_t vt = FIELD(uint32_t, self, 0);
    if ((uint8_t)CALL_THIS(FIELD(uint32_t, (uint8_t *)vt, 0x44), self)) {
        vt = FIELD(uint32_t, self, 0);
        return CALL_THIS(FIELD(uint32_t, (uint8_t *)vt, 0x10), self);
    }
    vt = FIELD(uint32_t, self, 0);
    if ((uint8_t)CALL_THIS(FIELD(uint32_t, (uint8_t *)vt, 0x1c), self)) {
        vt = FIELD(uint32_t, self, 0);
        CALL_THIS(FIELD(uint32_t, (uint8_t *)vt, 0x14), self);
    }
    vt = FIELD(uint32_t, self, 0);
    uint32_t a = CALL_THIS(FIELD(uint32_t, (uint8_t *)vt, 0x30), self);
    vt = FIELD(uint32_t, self, 0);
    uint32_t b = CALL_THIS(FIELD(uint32_t, (uint8_t *)vt, 0x28), self);
    if (b == a) {
        uint8_t *obj = FIELD(uint8_t *, self, 8);
        uint32_t ovt = FIELD(uint32_t, obj, 0);
        CALL_THIS(FIELD(uint32_t, (uint8_t *)ovt, 0x3c), obj, 0);
    }
    uint8_t *obj = FIELD(uint8_t *, self, 8);
    uint32_t ovt = FIELD(uint32_t, obj, 0);
    uint8_t r = (uint8_t)CALL_THIS(FIELD(uint32_t, (uint8_t *)ovt, 4), obj);
    FIELD(uint8_t, self, 0x34) = r;
    obj = FIELD(uint8_t *, self, 8);
    uint32_t arg = FIELD(uint32_t, self, 0x3c);
    ovt = FIELD(uint32_t, obj, 0);
    CALL_THIS(FIELD(uint32_t, (uint8_t *)ovt, 0x20), obj, arg);
    FIELD(uint8_t, self, 0x35) = 0;
    FIELD(uint32_t, self, 0x38) = 0;
    return FIELD(uint8_t, self, 0x34) == 0;
}
