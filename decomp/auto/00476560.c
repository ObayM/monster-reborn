#include "../pictures.h"

/* The counter of cards moved between deck and side deck. */
GAME_FN(0x476560, THISCALL, uint8_t *, SideBalance_Construct, (uint8_t *self)) {
    uint32_t stackframe[14];
    uint32_t text[4];
    uint8_t *frame = (uint8_t *)stackframe;
    uint32_t constructed, swap_text, prefix_text, value, picture, width, height;
    uint32_t font_length, mem, users, x;
    uint8_t alloc_byte;

    frame[2] = ORIG_STACK(uint8_t, 0x12);
    frame[3] = ORIG_STACK(uint8_t, 0x13);

    FIELD(uint32_t, frame, 0x10) = (uint32_t)self;
    CALL(ScreenObject_Construct, self, 1);

    FIELD(uint32_t, frame, 0x0c) = (uint32_t)(self + 0x10);
    CALL(ImageList_Construct, self + 0x10);

    alloc_byte = ORIG_STACK(uint8_t, 0x12);
    FIELD(uint8_t, self, 0x8c) = alloc_byte;
    CALL(String_Tidy, self + 0x8c, 0);

    FIELD(uint32_t, self, 0x10) = ADDR(Layout_Vtable);
    FIELD(uint32_t, self, 0x9c) = 0;
    FIELD(uint32_t, self, 0xa0) = 0;
    FIELD(uint32_t, self, 0xa4) = 0x100;
    CALL(Array_ConstructEach, self + 0xa8, 0x80, 3, AT_Surface_Construct, AT_Surface_Destruct);

    FIELD(uint32_t, self, 0x228) = 0;
    FIELD(uint32_t, self, 0x22c) = 1;
    FIELD(uint32_t, frame, 0x0c) = (uint32_t)(self + 0x230);
    CALL(ScreenObject_Construct, self + 0x230, 1);

    CALL(Surface_Construct, self + 0x240);

    FIELD(uint8_t, self, 0x2dc) = 1;
    FIELD(uint32_t, self, 0x2cc) = 0xffffffff;
    FIELD(uint32_t, self, 0x2d8) = 0xffffffff;
    FIELD(uint8_t, self, 0x2f0) = 0;
    FIELD(uint8_t, self, 0x2f1) = 0;
    FIELD(uint8_t, self, 0x2f2) = 0;
    FIELD(uint8_t, self, 0x2f3) = 0;
    FIELD(uint8_t, self, 0x2f4) = 1;
    FIELD(uint32_t, self, 0x2f8) = 0;
    FIELD(uint8_t, self, 0x2fd) = 1;
    FIELD(uint8_t, self, 0x2fe) = 0;
    FIELD(uint8_t, self, 0x304) = 0;
    FIELD(uint8_t, self, 0x305) = 1;
    FIELD(uint32_t, self, 0x230) = ADDR(Label_Vtable);
    FIELD(uint32_t, self, 0x2d4) = 0;
    FIELD(uint32_t, self, 0x2d0) = 0;
    FIELD(uint32_t, self, 0x2e4) = 0x10000;
    FIELD(uint32_t, self, 0x2e0) = 0x10000;

    users = Label_Users;
    Label_Users = users + 1;
    if (users == 0) {
        mem = CALL(Mem_Alloc, 0x8c);
        FIELD(uint32_t, frame, 0x14) = mem;
        if (mem != 0) {
            constructed = CALL(Layout_Construct, (uint8_t *)mem);
        } else {
            constructed = 0;
        }
        Label_Pictures = constructed;
    }

    value = (uint32_t)Mouse_Object;
    FIELD(uint8_t, self, 0x306) = 0;
    FIELD(uint32_t, self, 0x300) = value;

    FIELD(uint32_t, frame, 0x14) = (uint32_t)(self + 0x308);
    CALL(ScreenObject_Construct, self + 0x308, 1);

    CALL(Surface_Construct, self + 0x318);

    FIELD(uint8_t, self, 0x3b4) = 1;
    FIELD(uint32_t, self, 0x3a4) = 0xffffffff;
    FIELD(uint32_t, self, 0x3b0) = 0xffffffff;
    FIELD(uint8_t, self, 0x3c8) = 0;
    FIELD(uint8_t, self, 0x3c9) = 0;
    FIELD(uint8_t, self, 0x3ca) = 0;
    FIELD(uint8_t, self, 0x3cb) = 0;
    FIELD(uint8_t, self, 0x3cc) = 1;
    FIELD(uint32_t, self, 0x3d0) = 0;
    FIELD(uint8_t, self, 0x3d5) = 1;
    FIELD(uint8_t, self, 0x3d6) = 0;
    FIELD(uint8_t, self, 0x3dc) = 0;
    FIELD(uint8_t, self, 0x3dd) = 1;
    FIELD(uint32_t, self, 0x308) = ADDR(Label_Vtable);
    FIELD(uint32_t, self, 0x3ac) = 0;
    FIELD(uint32_t, self, 0x3a8) = 0;
    FIELD(uint32_t, self, 0x3bc) = 0x10000;
    FIELD(uint32_t, self, 0x3b8) = 0x10000;

    users = Label_Users;
    Label_Users = users + 1;
    if (users == 0) {
        mem = CALL(Mem_Alloc, 0x8c);
        FIELD(uint32_t, frame, 0x0c) = mem;
        if (mem != 0) {
            constructed = CALL(Layout_Construct, (uint8_t *)mem);
        } else {
            constructed = 0;
        }
        Label_Pictures = constructed;
    }

    value = (uint32_t)Mouse_Object;
    FIELD(uint8_t, self, 0x3de) = 0;
    FIELD(uint32_t, self, 0x3d8) = value;

    FIELD(uint32_t, self, 0x3f0) = 0;
    FIELD(uint32_t, self, 0x3f4) = 0;
    FIELD(uint32_t, self, 0x0) = ADDR(SideBalance_Vtable);

    swap_text = CALL(String_Construct, frame + 0x28, (const uint8_t *)STR(0x5ec478, "deck_c/kaban_swap.txt"), frame + 2);
    prefix_text = CALL(String_Construct, frame + 0x18, (const uint8_t *)STR(0x5eb5e0, "Mege/y/"), frame + 3);

    FIELD(uint32_t, frame, 0x14) = (uint32_t)text;
    CALL(String_Concat, text, prefix_text, swap_text);

    value = FIELD(uint32_t, self, 0x10);
    CALL_THIS(FIELD(uint32_t, (uint8_t *)value, 0), self + 0x10, text[0], text[1], text[2], text[3]);

    CALL(String_Tidy, frame + 0x18, 1);
    CALL(String_Tidy, frame + 0x28, 1);

    picture = CALL(ImageList_Get, self + 0x10, 3);
    value = FIELD(uint32_t, (uint8_t *)picture, 0);
    CALL_THIS(FIELD(uint32_t, (uint8_t *)value, 0x38), (uint8_t *)picture, frame + 4, frame + 8);

    height = FIELD(uint32_t, frame, 0x08);
    width = FIELD(uint32_t, frame, 0x04);
    value = FIELD(uint32_t, self, 0xa8);
    CALL_THIS(FIELD(uint32_t, (uint8_t *)value, 0x68), self + 0xa8, width, height, 0);

    height = FIELD(uint32_t, frame, 0x08);
    width = FIELD(uint32_t, frame, 0x04);
    value = FIELD(uint32_t, self, 0x128);
    CALL_THIS(FIELD(uint32_t, (uint8_t *)value, 0x68), self + 0x128, width, height, 0);

    height = FIELD(uint32_t, frame, 0x08);
    width = FIELD(uint32_t, frame, 0x04);
    value = FIELD(uint32_t, self, 0x1a8);
    CALL_THIS(FIELD(uint32_t, (uint8_t *)value, 0x68), self + 0x1a8, width, height, 0);

    CALL(SideBalance_SetPanel, self, 0, 3);

    alloc_byte = frame[3];
    FIELD(uint32_t, frame, 0x14) = (uint32_t)text;
    FIELD(uint32_t, frame, 0x0c) = (uint32_t)text;
    ((uint8_t *)text)[0] = alloc_byte;
    CALL(String_Tidy, text, 0);

    font_length = 0;
    while (*(const uint8_t *)(ADDR(SideBalance_FontFile) + font_length) != 0) {
        font_length++;
    }
    CALL(String_AssignN, text, (const uint8_t *)STR(0x5ec3c8, "deck_c/font.txt"), font_length);
    CALL(Label_LoadLayout, self + 0x230, text[0], text[1], text[2], text[3]);

    width = FIELD(uint32_t, frame, 0x04);
    x = 0x320u - width;
    FIELD(uint32_t, self, 0x2d0) = x;
    FIELD(uint32_t, self, 0x2d4) = 0xd2;
    CALL(Label_SetPicture, self + 0x230, 0x0c, 0x1a);

    alloc_byte = frame[3];
    FIELD(uint8_t, self, 0x306) = 1;
    FIELD(uint8_t, self, 0x234) = 0;
    FIELD(uint32_t, frame, 0x14) = (uint32_t)text;
    ((uint8_t *)text)[0] = alloc_byte;
    CALL(String_Tidy, text, 0);

    font_length = 0;
    while (*(const uint8_t *)(ADDR(SideBalance_FontFile) + font_length) != 0) {
        font_length++;
    }
    CALL(String_AssignN, text, (const uint8_t *)STR(0x5ec3c8, "deck_c/font.txt"), font_length);
    CALL(Label_LoadLayout, self + 0x308, text[0], text[1], text[2], text[3]);

    width = FIELD(uint32_t, frame, 0x04);
    FIELD(uint32_t, self, 0x3ac) = 0xd2;
    x = 0x320u - width;
    FIELD(uint32_t, self, 0x3a8) = x;
    FIELD(uint8_t, self, 0x30c) = 0;

    return self;
}
