#include "../decomp.h"

static void ReleaseStringRef_463ac0(uint8_t *p)
{
    if (p != 0) {
        uint8_t *hdr = p - 1;
        uint8_t c = *hdr;
        if (c == 0 || c == 0xff) {
            CALL_CDECL(0x54a2d0, hdr);
        } else {
            *hdr = (uint8_t)(c - 1);
        }
    }
}

/* builds "Mege/y/" + path, passes it to the virtual method of the object at 0x5f3380, then calls 0x46ff50 */
GAME_FN(0x463ac0, THISCALL, void, sub_463ac0,
        (uint32_t this_, uint32_t a1, uint8_t *path, uint32_t a3, uint32_t a4))
{
    uint32_t byval[4];
    uint8_t *base = (uint8_t *)guest_frame();
    const char *s;
    uint32_t obj, r1, r2, vtbl, fn;
    uint32_t t0, t1, t2, t3;
    uint32_t d2, d1;

    *(uint32_t *)(base + 0x14) = this_;
    s = path ? (const char *)path : (const char *)0x5da40c;
    obj = GAME_VAR(uint32_t, 0x5f3380);

    r1 = CALL_THIS(0x40e960, base + 0x2c, s, base + 0x12);
    r2 = CALL_THIS(0x40e960, base + 0x1c, (const char *)0x5eb5e0, base + 0x13);

    *(uint32_t *)(base + 0x18) = (uint32_t)((uint8_t *)byval);
    CALL_CDECL(0x40eed0, (uint8_t *)byval, r2, r1);

    t0 = *(uint32_t *)((uint8_t *)byval);
    t1 = *(uint32_t *)(((uint8_t *)byval + 4));
    t2 = *(uint32_t *)(((uint8_t *)byval + 8));
    t3 = *(uint32_t *)(((uint8_t *)byval + 12));

    vtbl = *(uint32_t *)obj;
    fn = *(uint32_t *)vtbl;
    CALL_THIS(fn, obj, t0, t1, t2, t3);

    d2 = *(uint32_t *)(base + 0x20);
    ReleaseStringRef_463ac0((uint8_t *)d2);
    d1 = *(uint32_t *)(base + 0x30);
    *(uint32_t *)(base + 0x20) = 0;
    *(uint32_t *)(base + 0x24) = 0;
    *(uint32_t *)(base + 0x28) = 0;
    ReleaseStringRef_463ac0((uint8_t *)d1);

    CALL_THIS(0x46ff50, *(uint32_t *)(base + 0x14), 0, 0);
    ReleaseStringRef_463ac0(path);
}
