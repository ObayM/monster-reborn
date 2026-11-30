#include "../decomp.h"

/* builds the "Mege/y/" + path string, passes it to the virtual method of the object at 0x5f3380, then calls 0x46ff50(this,0,0) */
GAME_FN(0x463ac0, THISCALL, void, sub_463ac0, (uint32_t this_, uint32_t a1, char *path, uint32_t a3, uint32_t a4)) {
    uint32_t *esi = GAME_VAR(uint32_t *, 0x5f3380);
    uint32_t obj1[4];
    uint32_t obj2[4];
    uint32_t tmp[4];
    uint8_t d1, d2;
    uint32_t r1, r2;
    const char *s = path ? (const char *)path : (const char *)0x5da40c;
    char *p;
    char c;

    r1 = CALL_THIS(0x40e960, obj1, s, &d1);
    r2 = CALL_THIS(0x40e960, obj2, (const char *)0x5eb5e0, &d2);
    CALL_CDECL(0x40eed0, tmp, r2, r1);
    CALL_THIS(((uint32_t *)esi[0])[0], esi, tmp[0], tmp[1], tmp[2], tmp[3]);

    if (obj2[1] != 0) {
        p = (char *)obj2[1] - 1;
        c = *p;
        if (c == 0 || (uint8_t)c == 0xff) {
            CALL_CDECL(0x54a2d0, p);
        } else {
            *p = (char)(c - 1);
        }
    }
    {
        uint32_t o1 = obj1[1];
        obj2[1] = 0;
        obj2[2] = 0;
        obj2[3] = 0;
        if (o1 != 0) {
            p = (char *)o1 - 1;
            c = *p;
            if (c == 0 || (uint8_t)c == 0xff) {
                CALL_CDECL(0x54a2d0, p);
            } else {
                *p = (char)(c - 1);
            }
        }
    }

    CALL_THIS(0x46ff50, this_, 0, 0);

    if (path != 0) {
        c = path[-1];
        if (c == 0 || (uint8_t)c == 0xff) {
            CALL_CDECL(0x54a2d0, path - 1);
        } else {
            path[-1] = (char)(c - 1);
        }
    }
}
