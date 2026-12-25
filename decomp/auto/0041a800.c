#include "../decomp.h"

/* initialises the card-list controller and its global loaders and subobjects */
GAME_FN(0x41a800, THISCALL, uint32_t, CardInfo_Construct, (uint8_t *self))
{
    uint8_t stack13;
    uint32_t temp1[4], temp2[4], localObj[4];
    uint32_t old, a, b, r, s, obj, vt, fn, p1, p2, ret, res, val, nptr;
    uint8_t *edi;

    stack13 = ORIG_STACK(uint8_t, 0x13);

    CALL(ScreenObject_Construct, self, 1);
    FIELD(uint32_t, self, 0x14) = 0xffffffffu;
    FIELD(uint32_t, self, 0x10) = 0;
    FIELD(uint32_t, self, 0x18) = ADDR(CardArt_Vtable);

    old = CardArt_Users;
    CardArt_Users = old + 1;
    if (old == 0) {
        a = CALL(Mem_Alloc, 0x8c);
        r = 0;
        if (a != 0) {
            r = CALL(Layout_Construct, a);
        }
        CardArt_FullList = (Layout *)(r);

        b = CALL(Mem_Alloc, 0x8c);
        s = 0;
        if (b != 0) {
            s = CALL(Layout_Construct, b);
        }
        CardArt_MiniList = (Layout *)(s);

        ((uint8_t *)temp1)[0] = stack13;
        CALL(String_Tidy, temp1, 0);
        CALL(String_AssignN, temp1, STR(0x5eb89c, "Mege/card/list_card.txt"), __builtin_strlen((char *)STR(0x5eb89c, "Mege/card/list_card.txt")));

        obj = (uint32_t)CardArt_FullList;
        vt = FIELD(uint32_t, (void *)obj, 0);
        fn = FIELD(uint32_t, (void *)vt, 0);
        CALL_THIS(fn, obj, temp1[0], temp1[1], temp1[2], temp1[3]);

        CALL(String_Construct, temp2, (uint32_t)STR(0x5eb884, "Mege/mini/list_card.txt"), (uint32_t)&stack13);

        obj = (uint32_t)CardArt_MiniList;
        vt = FIELD(uint32_t, (void *)obj, 0);
        fn = FIELD(uint32_t, (void *)vt, 0);
        CALL_THIS(fn, obj, temp2[0], temp2[1], temp2[2], temp2[3]);

        obj = (uint32_t)CardArt_FullList;
        p1 = CALL(ImageList_Get, obj, 0);
        vt = FIELD(uint32_t, (void *)p1, 0);
        fn = FIELD(uint32_t, (void *)vt, 0x38);
        CALL_THIS(fn, p1, 0x5f2ffc, 0x5f3000);

        obj = (uint32_t)CardArt_MiniList;
        p2 = CALL(ImageList_Get, obj, 0);
        vt = FIELD(uint32_t, (void *)p2, 0);
        fn = FIELD(uint32_t, (void *)vt, 0x38);
        CALL_THIS(fn, p2, 0x5f3004, 0x5f3008);
    }

    CALL(ImageList_Construct, self + 0x1c);

    FIELD(uint8_t, self, 0x98) = stack13;
    CALL(String_Tidy, self + 0x98, 0);
    FIELD(uint32_t, self, 0x1c) = ADDR(Layout_Vtable);

    FIELD(uint8_t, self, 0xa8) = stack13;
    CALL(String_Tidy, self + 0xa8, 0);

    edi = self + 0xb8;
    FIELD(uint32_t, edi, 0x04) = 0;
    FIELD(uint32_t, edi, 0x00) = 0x5da904;
    FIELD(uint32_t, edi, 0x0c) = 0;
    FIELD(uint32_t, edi, 0x08) = 0;

    FIELD(uint32_t, self, 0xc8) = ADDR(TextLayoutRef_BaseVtable);
    CALL(SharedRef_InitTextLayout, self + 0xcc, 0, 0);
    FIELD(uint32_t, self, 0xc8) = ADDR(TextLayoutRef_Vtable);

    obj = TextLayout_Factory;
    vt = FIELD(uint32_t, (void *)obj, 0);
    fn = FIELD(uint32_t, (void *)vt, 4);
    ret = CALL_THIS(fn, obj, (uint32_t)localObj);

    CALL(SharedRef_Assign, self + 0xcc, ret);
    CALL(SharedRef_DestructTextLayout, localObj);
    CALL(TextSprite_Init, self + 0xdc);

    FIELD(uint32_t, self, 0x00) = ADDR(CardInfo_Vtable);
    FIELD(uint32_t, self, 0x0c) = 0xffffff00;

    res = CALL(TextLayout_CreateStyle, (uint32_t)localObj);

    if ((uint32_t)edi != res) {
        vt = FIELD(uint32_t, edi, 0);
        fn = FIELD(uint32_t, (void *)vt, 4);
        CALL_THIS(fn, edi);

        if (FIELD(uint32_t, (void *)res, 8) != 0) {
            FIELD(uint32_t, edi, 8) = res;
            val = FIELD(uint32_t, (void *)res, 0x0c);
            FIELD(uint32_t, edi, 0x0c) = val;
            nptr = FIELD(uint32_t, (void *)res, 0x0c);
            FIELD(uint32_t, (void *)nptr, 8) = (uint32_t)edi;
            FIELD(uint32_t, (void *)res, 0x0c) = (uint32_t)edi;
        }
        val = FIELD(uint32_t, (void *)res, 4);
        FIELD(uint32_t, edi, 4) = val;
    }

    localObj[0] = 0x5da904;
    CALL(SharedRef_Release, localObj);
    CALL(ImageList_LoadGameFile, self + 0x1c, (uint32_t)STR(0x5eb8b4, "duel/card/icon.txt"));

    FIELD(uint32_t, self, 0x1cc) = 0xffff;
    FIELD(uint32_t, self, 0x1d8) = 0xffff;
    FIELD(uint32_t, self, 0x1b8) = 0xe;
    FIELD(uint32_t, self, 0x1d0) = 0xff00;
    FIELD(uint32_t, self, 0x1d4) = 0xffffff;

    return (uint32_t)self;
}
