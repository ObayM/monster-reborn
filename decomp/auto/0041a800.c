#include "../decomp.h"

/* initialises the card-list controller and its global loaders and subobjects */
GAME_FN(0x41a800, THISCALL, uint32_t, CardList_Init_41a800, (uint8_t *self))
{
    uint8_t stack13;
    uint32_t temp1[4], temp2[4], localObj[4];
    uint32_t old, a, b, r, s, obj, vt, fn, p1, p2, ret, res, val, nptr;
    uint8_t *edi;

    stack13 = ORIG_STACK(uint8_t, 0x13);

    CALL(sub_45cf80, self, 1);
    FIELD(uint32_t, self, 0x14) = 0xffffffffu;
    FIELD(uint32_t, self, 0x10) = 0;
    FIELD(uint32_t, self, 0x18) = 0x5da888;

    old = GAME_VAR(uint32_t, 0x5f2ff0);
    GAME_VAR(uint32_t, 0x5f2ff0) = old + 1;
    if (old == 0) {
        a = CALL(new_54a1d0, 0x8c);
        r = 0;
        if (a != 0) {
            r = CALL(sub_41ae80, a);
        }
        GAME_VAR(uint32_t, 0x5f2ff8) = r;

        b = CALL(new_54a1d0, 0x8c);
        s = 0;
        if (b != 0) {
            s = CALL(sub_41ae80, b);
        }
        GAME_VAR(uint32_t, 0x5f2ff4) = s;

        ((uint8_t *)temp1)[0] = stack13;
        CALL(RefString_Release, temp1, 0);
        CALL(String_AssignN, temp1, STR(0x5eb89c, "Mege/card/list_card.txt"), __builtin_strlen((char *)STR(0x5eb89c, "Mege/card/list_card.txt")));

        obj = GAME_VAR(uint32_t, 0x5f2ff8);
        vt = FIELD(uint32_t, (void *)obj, 0);
        fn = FIELD(uint32_t, (void *)vt, 0);
        CALL_THIS(fn, obj, temp1[0], temp1[1], temp1[2], temp1[3]);

        CALL(String_Construct, temp2, (uint32_t)STR(0x5eb884, "Mege/mini/list_card.txt"), (uint32_t)&stack13);

        obj = GAME_VAR(uint32_t, 0x5f2ff4);
        vt = FIELD(uint32_t, (void *)obj, 0);
        fn = FIELD(uint32_t, (void *)vt, 0);
        CALL_THIS(fn, obj, temp2[0], temp2[1], temp2[2], temp2[3]);

        obj = GAME_VAR(uint32_t, 0x5f2ff8);
        p1 = CALL(sub_417f40, obj, 0);
        vt = FIELD(uint32_t, (void *)p1, 0);
        fn = FIELD(uint32_t, (void *)vt, 0x38);
        CALL_THIS(fn, p1, 0x5f2ffc, 0x5f3000);

        obj = GAME_VAR(uint32_t, 0x5f2ff4);
        p2 = CALL(sub_417f40, obj, 0);
        vt = FIELD(uint32_t, (void *)p2, 0);
        fn = FIELD(uint32_t, (void *)vt, 0x38);
        CALL_THIS(fn, p2, 0x5f3004, 0x5f3008);
    }

    CALL(Ctor_413890, self + 0x1c);

    FIELD(uint8_t, self, 0x98) = stack13;
    CALL(RefString_Release, self + 0x98, 0);
    FIELD(uint32_t, self, 0x1c) = 0x5da45c;

    FIELD(uint8_t, self, 0xa8) = stack13;
    CALL(RefString_Release, self + 0xa8, 0);

    edi = self + 0xb8;
    FIELD(uint32_t, edi, 0x04) = 0;
    FIELD(uint32_t, edi, 0x00) = 0x5da904;
    FIELD(uint32_t, edi, 0x0c) = 0;
    FIELD(uint32_t, edi, 0x08) = 0;

    FIELD(uint32_t, self, 0xc8) = 0x5da8dc;
    CALL(SharedRef_Init_41cc60, self + 0xcc, 0, 0);
    FIELD(uint32_t, self, 0xc8) = 0x5da8b4;

    obj = GAME_VAR(uint32_t, 0x5f33d4);
    vt = FIELD(uint32_t, (void *)obj, 0);
    fn = FIELD(uint32_t, (void *)vt, 4);
    ret = CALL_THIS(fn, obj, (uint32_t)localObj);

    CALL(SharedRef_Assign, self + 0xcc, ret);
    CALL(SharedRef_Dtor_41cc90, localObj);
    CALL(TextSprite_Init, self + 0xdc);

    FIELD(uint32_t, self, 0x00) = 0x5da88c;
    FIELD(uint32_t, self, 0x0c) = 0xffffff00;

    res = CALL(sub_41af00, (uint32_t)localObj);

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
    CALL(sub_413db0, self + 0x1c, (uint32_t)STR(0x5eb8b4, "duel/card/icon.txt"));

    FIELD(uint32_t, self, 0x1cc) = 0xffff;
    FIELD(uint32_t, self, 0x1d8) = 0xffff;
    FIELD(uint32_t, self, 0x1b8) = 0xe;
    FIELD(uint32_t, self, 0x1d0) = 0xff00;
    FIELD(uint32_t, self, 0x1d4) = 0xffffff;

    return (uint32_t)self;
}
