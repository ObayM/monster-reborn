#include "../decomp.h"

static void ReleaseStringRef_463ac0(uint8_t *p)
{
    if (p != 0) {
        uint8_t *hdr = p - 1;
        uint8_t c = *hdr;
        if (c == 0 || c == 0xff) {
            CALL(Mem_Free, hdr);
        } else {
            *hdr = (uint8_t)(c - 1);
        }
    }
}

/* builds "Mege/y/" + path, passes it to a virtual method, then calls sub_46ff50 */
GAME_FN(0x463ac0, THISCALL, void, sub_463ac0,
        (uint32_t this_, uint32_t a1, uint8_t *path, uint32_t a3, uint32_t a4))
{
    uint32_t byval[4] = { 0, 0, 0, 0 };
    uint8_t *base = (uint8_t *)guest_frame();
    const char *s;
    uint32_t obj, r1, r2, vtbl, fn;
    uint32_t t0, t1, t2, t3;
    uint32_t d2, d1;

    *(uint32_t *)(base + 0x14) = this_;
    s = path ? (const char *)path : (const char *)ADDR(String_Empty);
    obj = GAME_VAR(uint32_t, 0x5f3380);

    r1 = CALL(String_Construct, base + 0x2c, s, base + 0x12);
    r2 = CALL(String_Construct, base + 0x1c, (const char *)STR(0x5eb5e0, "Mege/y/"), base + 0x13);

    *(uint32_t *)(base + 0x18) = (uint32_t)(base - 0x10);
    CALL(StrCopyAppend_40eed0, (uint8_t *)byval, r2, r1);

    t0 = byval[0];
    t1 = byval[1];
    t2 = byval[2];
    t3 = byval[3];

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

    CALL(sub_46ff50, *(uint32_t *)(base + 0x14), 0, 0);
    ReleaseStringRef_463ac0(path);
}
