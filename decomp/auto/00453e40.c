#include "../decomp.h"

/* Tears down an object: releases its tree/vector members, shared globals, refcounted buffer and subobjects. */
GAME_FN(0x453e40, THISCALL, uint32_t, ExodiaEffect_Destruct, (uint8_t *self)) {
    uint32_t l10, l14, l20, l24, l28;
    uint32_t *r1, *r2;
    uint32_t u3, u4;
    uint32_t base;
    uint8_t *vec;
    uint32_t p, end, fn;
    uint32_t count, obj, vt;
    uint8_t *sub;
    uint32_t refp, buf;
    uint8_t al;
    uint32_t first, last;
    uint8_t *vec2;

    *(uint32_t *)(self + 0xa8) = ADDR(ObjectList_Vtable);
    base = (uint32_t)(self + 0xa8);
    l10 = base;

    r1 = (uint32_t *)CALL(DwordMap_FindUpper, ADDR(ObjectList_Set), &l20, &l10);
    r2 = (uint32_t *)CALL(DwordMap_FindLower, ADDR(ObjectList_Set), &l24, &l10);

    u3 = *r1;
    u4 = *r2;

    l14 = 0u;
    CALL(Map_CountRange, u4, u3, &l14);
    CALL(DwordMap_EraseRange, ADDR(ObjectList_Set), &l28, u4, u3);

    vec = base ? (uint8_t *)(base + 4u) : (uint8_t *)0;
    p = *(uint32_t *)(vec + 4);
    end = *(uint32_t *)(vec + 8);
    while (p != end) {
        fn = **(uint32_t **)p;
        CALL_THIS(fn, p, 0u);
        p += 0x10u;
    }

    CALL(Mem_Free, *(uint32_t *)(vec + 4));
    *(uint32_t *)(vec + 4) = 0u;
    *(uint32_t *)(vec + 8) = 0u;
    *(uint32_t *)(vec + 12) = 0u;

    *(uint32_t *)(self + 0xa4) = ADDR(CardArt_Vtable);

    count = CardArt_Users - 1u;
    CardArt_Users = count;
    if (count == 0u) {
        obj = (uint32_t)CardArt_FullList;
        if (obj != 0u) {
            vt = *(uint32_t *)obj;
            CALL_THIS(*(uint32_t *)(vt + 0x34), obj, 1u);
            CardArt_FullList = (Layout *)(0u);
        }
        obj = (uint32_t)CardArt_MiniList;
        if (obj != 0u) {
            vt = *(uint32_t *)obj;
            CALL_THIS(*(uint32_t *)(vt + 0x34), obj, 1u);
            CardArt_MiniList = (Layout *)(0u);
        }
    }

    sub = self + 0x18;
    refp = *(uint32_t *)(self + 0x98);
    if (refp != 0u) {
        buf = refp - 1u;
        al = *(uint8_t *)buf;
        if (al == 0u || al == 0xffu) {
            CALL(Mem_Free, buf);
        } else {
            *(uint8_t *)buf = (uint8_t)(al - 1u);
        }
    }

    *(uint32_t *)(sub + 0x80) = 0u;
    *(uint32_t *)(sub + 0x84) = 0u;
    *(uint32_t *)(sub + 0x88) = 0u;
    *(uint32_t *)sub = ADDR(ImageList_Vtable);

    CALL_THIS(GAME_VAR(uint32_t, ADDR(ImageList_Vtable) + 0x14), sub, 0x7fffffffu);

    last = *(uint32_t *)(sub + 0x64);
    first = *(uint32_t *)(sub + 0x60);
    vec2 = sub + 0x5c;
    CALL(OwnVec_Erase, vec2, first, last);
    CALL(OwnVec_Clear, vec2);
    CALL(AssetList_Destruct, sub);

    return CALL(ScreenObject_Destruct, self);
}
