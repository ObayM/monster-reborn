#include "../decomp.h"

/* vtable-driven helper: runs two virtual hooks on this, then tries to submit via a service object, else falls back */
GAME_FN(0x4abf40, THISCALL, uint32_t, sub_4abf40, (uint32_t *self, uint32_t *p1, char *p2)) {
    uint32_t a = (uint32_t)p1;
    uint32_t b = (uint32_t)p2;
    uint32_t *obj;
    uint32_t r;

    CALL_THIS(((uint32_t *)self[0])[0x5c / 4], self);
    CALL_THIS(((uint32_t *)self[0])[0xd8 / 4], self);
    r = CALL_CDECL(0x494470);
    if (FIELD(uint32_t, r, 8) == 0) {
        return 1;
    }
    if (*p2 != '\0') {
        uint8_t flag = FIELD(uint8_t, self, 0x68);
        b = ((flag != 0) ? 0x800u : 0u) + 4;
        obj = (uint32_t *)CALL_THIS(0x4ac0f0, p1);
        r = CALL_STD(((uint32_t *)obj[0])[0x30 / 4], obj, &b, (uint8_t *)self + 4);
        if (r == 0) {
            CALL_THIS(((uint32_t *)p1[0])[0x38 / 4], p1, (uint8_t *)self + 0x3c, (uint8_t *)self + 0x40);
            CALL_THIS(0x4b1160, self, 0);
            CALL_THIS(0x4ac000, self);
            return 0;
        }
        *p2 = '\0';
    }
    CALL_THIS(((uint32_t *)p1[0])[0x38 / 4], p1, &a, &b);
    CALL_THIS(((uint32_t *)self[0])[0xe0 / 4], self, a, b, 0, 0);
    return 0;
}
