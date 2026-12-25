#include "../decomp.h"

/* constructor: builds base and sub-objects, sets vtables, loads "Mege/y/" + "duel/effect/affect.txt" and does initial setup through virtuals */
GAME_FN(0x40dac0, THISCALL, uint32_t, AffectMarks_Construct, (uint8_t *edi)) {
    uint8_t *esi, *ebp;
    uint8_t b12 = ORIG_STACK(uint8_t, 0x12);
    uint8_t b13 = ORIG_STACK(uint8_t, 0x13);
    uint32_t tmp1[4], tmp2[4], buf[4], v[3];
    uint32_t r1, r2;
    uint8_t *p;

    CALL(ScreenObject_Construct, edi, 1);
    esi = edi + 0x18;
    FIELD(uint32_t, edi, 0x10) = 0;
    CALL(AssetList_Construct, esi);
    ORIG_STACK(uint32_t, -0x24) = (uint32_t)(uintptr_t)edi;
    FIELD(uint32_t, esi, 0) = ADDR(ImageList_BaseVtable);
    CALL(Vector_Construct, esi + 0x5c);
    FIELD(uint32_t, esi, 0) = ADDR(ImageList_Vtable);
    FIELD(uint8_t, esi, 0x6c) = 0;
    FIELD(uint32_t, esi, 0x78) = 0;
    FIELD(uint32_t, esi, 0x74) = 0;
    FIELD(uint32_t, esi, 0x70) = 0;
    FIELD(uint8_t, esi, 0x7c) = b12;
    CALL(String_Tidy, esi + 0x7c, 0);
    FIELD(uint32_t, esi, 0) = ADDR(Layout_Vtable);
    ebp = edi + 0xa4;
    CALL(Surface_Construct, ebp);
    FIELD(uint32_t, edi, 0x124) = 0;
    FIELD(uint32_t, edi, 0) = ADDR(AffectMarks_Vtable);
    FIELD(uint32_t, edi, 0xc) = 0x101;

    r1 = CALL(String_Construct, tmp1, (const char *)STR(0x5eb5e8, "duel/effect/affect.txt"), &b12);
    r2 = CALL(String_Construct, tmp2, (const char *)STR(0x5eb5e0, "Mege/y/"), &b13);
    CALL(String_Concat, buf, r2, r1);
    CALL_THIS(FIELD(uint32_t *, esi, 0)[0], esi, buf[0], buf[1], buf[2], buf[3]);
    CALL(String_Tidy, tmp2, 1);

    p = (uint8_t *)tmp1[1];
    if (p != 0) {
        uint8_t *c = p - 1;
        uint8_t al = *c;
        if (al == 0 || al == 0xff) {
            CALL(Mem_Free, (uint32_t)(uintptr_t)c);
        } else {
            *c = (uint8_t)(al - 1);
        }
    }

    v[0] = 1;
    v[1] = ORIG_STACK(uint32_t, 0x18);
    v[2] = ORIG_STACK(uint32_t, 0x1c);
    {
        uint32_t *obj = FIELD(uint32_t *, esi, 0x50);
        CALL_THIS(((uint32_t *)obj[0])[0], obj, &v[0]);
    }
    CALL_THIS(FIELD(uint32_t *, esi, 0)[2], esi, v[0], 0xffffffff);
    FIELD(uint32_t *, esi, 0x28)[v[0]] = 0;
    {
        uint32_t *tbl = FIELD(uint32_t *, esi, 0x60);
        uint32_t *obj = (uint32_t *)tbl[v[0] * 2 + 1];
        CALL_THIS(((uint32_t *)obj[0])[0x38 / 4], obj, &v[2], &v[1]);
    }
    {
        uint32_t *vt = FIELD(uint32_t *, ebp, 0);
        CALL_THIS(vt[0x68 / 4], ebp, v[2], v[1], 1);
    }
    return (uint32_t)edi;
}
