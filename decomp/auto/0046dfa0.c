#include "../decomp.h"

/* constructor for deck-construction bar UI object: initializes base/member fields, loads "Mege/y/deck_c/kaban_bar.txt", and applies dimensions */
GAME_FN(0x46dfa0, THISCALL, void *, TrunkBar_Construct, (void *self)) {
    uint8_t *esi = (uint8_t *)self;
    uint8_t *edi;
    uint32_t tmp1[4] = {0};
    uint32_t tmp2[4] = {0};
    uint32_t str_a[4] = {0};
    uint32_t str_b[4] = {0};
    uint8_t alloc1 = ORIG_STACK(uint8_t, 0x12);
    uint8_t alloc2 = ORIG_STACK(uint8_t, 0x13);
    uint32_t out_x1 = 0, out_y1 = 0;
    uint32_t out_x2 = 0, out_y2 = 0;
    uint32_t r, a, b, obj;
    uint8_t al;

    CALL(SharedRef_ConstructMouse, esi + 4, 0, 0);
    FIELD(uint32_t, esi, 0x20) = 0;
    FIELD(uint32_t, esi, 0x18) = 0;
    FIELD(uint32_t, esi, 0x1c) = 0;
    FIELD(uint32_t, esi, 0x14) = 0;
    FIELD(uint32_t, esi, 0x2c) = 0xffffffff;
    FIELD(uint32_t, esi, 0x34) = 0xffffffff;
    FIELD(uint32_t, esi, 0x00) = ADDR(ScrollBar_Vtable);
    FIELD(uint32_t, esi, 0x28) = 0;
    FIELD(uint8_t, esi, 0x3c) = 0;
    FIELD(uint32_t, esi, 0x40) = 0x10;
    FIELD(uint32_t, esi, 0x44) = 0x10;
    FIELD(uint32_t, esi, 0x48) = 0x10;
    FIELD(uint32_t, esi, 0x4c) = 0x80;
    FIELD(uint8_t, esi, 0x50) = 0;
    FIELD(uint32_t, esi, 0x58) = 0;
    FIELD(uint32_t, esi, 0x5c) = 0x70;
    FIELD(uint32_t, esi, 0x54) = 0;

    r = CALL(Mouse_Get);
    CALL(SharedRef_ConstructMouse, tmp1, r, 0);
    CALL(Control_SetMouse, esi, tmp1[0], tmp1[1], tmp1[2], tmp1[3]);

    edi = esi + 0x64;
    CALL(ImageList_Construct, edi);
    FIELD(uint8_t, edi, 0x7c) = alloc1;
    CALL(String_Tidy, edi + 0x7c, 0);
    FIELD(uint32_t, edi, 0) = ADDR(Layout_Vtable);
    FIELD(uint32_t, esi, 0) = ADDR(TrunkBar_Vtable);

    a = CALL(String_Construct, str_a, (const char *)STR(0x5ec40c, "deck_c/kaban_bar.txt"), &alloc1);
    b = CALL(String_Construct, str_b, (const char *)STR(0x5eb5e0, "Mege/y/"), &alloc2);
    CALL(String_Concat, tmp2, b, a);
    CALL_THIS(FIELD(uint32_t *, edi, 0)[0], edi, tmp2[0], tmp2[1], tmp2[2], tmp2[3]);
    CALL(String_Tidy, str_b, 1);
    CALL(String_Tidy, str_a, 1);

    obj = CALL(ImageList_Get, edi, 0);
    CALL_THIS(FIELD(uint32_t *, obj, 0)[0x38 / 4], obj, &out_x1, &out_y1);
    obj = CALL(ImageList_Get, edi, 2);
    CALL_THIS(FIELD(uint32_t *, obj, 0)[0x38 / 4], obj, &out_x2, &out_y2);

    FIELD(uint32_t, esi, 0x40) = out_y2;
    FIELD(uint32_t, esi, 0x44) = out_y2;
    al = FIELD(uint8_t, esi, 0x3c);
    FIELD(uint32_t, esi, 0x48) = out_y1;
    FIELD(uint32_t, esi, 0x4c) = 0x1d2;
    FIELD(uint32_t, esi, 0x60) = 5;
    FIELD(uint8_t, esi, 0x50) = 0;
    if (al != 1) {
        FIELD(uint8_t, esi, 0x3c) = 1;
        FIELD(uint32_t, esi, 0x34) = 0xffffffff;
    }
    FIELD(uint32_t, esi, 0x54) = 0;
    FIELD(uint32_t, esi, 0x14) = 0x307;
    FIELD(uint32_t, esi, 0x1c) = 0x32;
    FIELD(uint32_t, esi, 0x18) = 0;
    FIELD(uint32_t, esi, 0x20) = 0;
    return self;
}
