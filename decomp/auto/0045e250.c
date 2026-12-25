#include "../decomp.h"

/* constructor: initializes base and embedded sub-object, loads "Mege/y/duel/help/help.txt", sets this[4] = -1 */
GAME_FN(0x45e250, THISCALL, uint8_t *, HelpTip_Construct, (uint8_t *self)) {
    uint8_t *sub = self + 0x1c;
    uint8_t pad1 = ORIG_STACK(uint8_t, 0x12);
    uint8_t pad2 = ORIG_STACK(uint8_t, 0x13);
    uint32_t s1[4] = {0, 0, 0, 0};
    uint32_t s2[4] = {0, 0, 0, 0};
    uint32_t buf[4] = {0, 0, 0, 0};
    uint32_t a, b, p;
    uint8_t c;

    CALL(ScreenObject_Construct, self, 1);
    FIELD(uint32_t, self, 0x14) = 0;
    CALL(AssetList_Construct, sub);
    FIELD(uint32_t, sub, 0) = ADDR(ImageList_BaseVtable);
    CALL(Vector_Construct, sub + 0x5c);
    FIELD(uint32_t, sub, 0) = ADDR(ImageList_Vtable);
    FIELD(uint8_t, sub, 0x6c) = 0;
    FIELD(uint32_t, sub, 0x78) = 0;
    FIELD(uint32_t, sub, 0x74) = 0;
    FIELD(uint32_t, sub, 0x70) = 0;
    FIELD(uint8_t, sub, 0x7c) = pad1;
    CALL(String_Tidy, sub + 0x7c, 0);
    FIELD(uint32_t, sub, 0) = ADDR(Layout_Vtable);
    FIELD(uint32_t, self, 0) = ADDR(HelpTip_Vtable);
    FIELD(uint32_t, self, 0xc) = 0xf00;

    a = CALL(String_Construct, s1, (const char *)ADDR(HelpTip_HelpFilePath), &pad1);
    b = CALL(String_Construct, s2, (const char *)STR(0x5eb5e0, "Mege/y/"), &pad2);
    CALL(String_Concat, buf, b, a);
    CALL_THIS(((uint32_t *)FIELD(uint32_t, sub, 0))[0], sub, buf[0], buf[1], buf[2], buf[3]);

    p = s2[1];
    if (p != 0) {
        c = FIELD(uint8_t, p - 1, 0);
        if (c == 0 || c == 0xff) {
            CALL(Mem_Free, p - 1);
        } else {
            FIELD(uint8_t, p - 1, 0) = (uint8_t)(c - 1);
        }
    }
    s2[1] = 0;
    s2[2] = 0;
    s2[3] = 0;

    p = s1[1];
    if (p != 0) {
        c = FIELD(uint8_t, p - 1, 0);
        if (c == 0 || c == 0xff) {
            CALL(Mem_Free, p - 1);
        } else {
            FIELD(uint8_t, p - 1, 0) = (uint8_t)(c - 1);
        }
    }

    GAME_VAR(uint32_t, ADDR(Hint_Wanted)) = 0xffffffff;
    FIELD(uint32_t, self, 0x10) = 0xffffffff;
    return self;
}
