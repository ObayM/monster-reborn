#include "../decomp.h"

/* constructor for the duel-effect object: chains sub-object ctors/vtables, decodes the 16-bit card field, builds the effect path string and notifies the parent */
GAME_FN(0x450c30, THISCALL, uint32_t, BreakEffect_Construct, (uint32_t self, uint32_t arg1, uint32_t arg2))
{
    uint8_t *frame = (uint8_t *)guest_frame();
    uint32_t esi, edi, t, w, eax1, eax2, p, flag, vtbl, fn;
    uint64_t r;
    uint32_t v[4];

    CALL(ScreenObject_Construct, self, 1);
    esi = self + 0x20;
    *(uint32_t *)(self + 0x10) = 0;
    CALL(AssetList_Construct, esi);
    *(uint32_t *)(esi) = ADDR(ImageList_BaseVtable);
    CALL(Vector_Construct, esi + 0x5c);
    *(uint32_t *)(esi) = ADDR(ImageList_Vtable);
    *(uint8_t *)(esi + 0x6c) = 0;
    *(uint32_t *)(esi + 0x78) = 0;
    *(uint32_t *)(esi + 0x74) = 0;
    *(uint32_t *)(esi + 0x70) = 0;
    *(uint8_t *)(esi + 0x7c) = (uint8_t)arg2;
    CALL(String_Tidy, esi + 0x7c, 0);
    *(uint32_t *)(esi) = ADDR(Layout_Vtable);

    edi = self + 0xac;
    CALL(CardArt_ConstructBase, edi);
    *(uint32_t *)(edi + 0x4) = 0xffffffff;
    *(uint32_t *)(edi + 0xc) = 0;
    *(uint32_t *)(edi + 0x8) = ADDR(SharedRef_CardPictureVtable);
    *(uint32_t *)(edi + 0x14) = 0;
    *(uint32_t *)(edi + 0x10) = 0;
    CALL(SharedRef_InitCardPicture, edi + 0x18, 0, 0);
    CALL(SharedRef_InitCardPicture, edi + 0x28, 0, 0);
    CALL(SharedRef_InitCardPicture, edi + 0x38, 0, 0);
    CALL(SharedRef_InitCardPicture, edi + 0x48, 0, 0);

    *(uint32_t *)(self) = ADDR(BreakEffect_Vtable);

    w = *(uint16_t *)arg2;
    if ((w & 0x3e) == 0x16)
        t = ((w >> 6) & 0xff) * 0x10 + 0x201;
    else
        t = 0x110;
    *(uint32_t *)(self + 0xc) = t;

    w = *(uint16_t *)arg2;
    r = CALL64(Place_GetScreenPos, w & 1, (w >> 1) & 0x1f, (w >> 6) & 0xff);
    *(uint32_t *)(self + 0x14) = (uint32_t)r;
    *(uint32_t *)(self + 0x18) = (uint32_t)(r >> 32);

    w = *(uint16_t *)arg2;
    *(uint16_t *)(self + 0x1c) = (uint16_t)w;
    eax1 = CALL(String_Construct, frame + 0x30, STR(0x5ebd30, "duel/effect/break.txt"), frame + 0x54);
    *(uint32_t *)(frame + 0x14) = eax1;
    eax2 = CALL(String_Construct, frame + 0x20, STR(0x5eb5e0, "Mege/y/"), frame + 0x13);

    CALL(String_Concat, v, eax2, eax1);
    vtbl = *(uint32_t *)(esi);
    fn = *(uint32_t *)vtbl;
    CALL_THIS(fn, esi, v[0], v[1], v[2], v[3]);

    CALL(String_Tidy, frame + 0x20, 1);

    p = *(uint32_t *)(frame + 0x34);
    if (p != 0) {
        uint8_t c = *(uint8_t *)(p - 1);
        if (c == 0 || c == 0xff)
            CALL(Mem_Free, p - 1);
        else
            *(uint8_t *)(p - 1) = (uint8_t)(c - 1);
    }

    w = *(uint16_t *)arg2;
    flag = ((w & 0x8000) != 0) ? arg1 : 0;
    CALL(CardArt_SetCard, self + 0xac, flag);
    CALL(Sound_Play, 0x10000008, 0);
    return self;
}
