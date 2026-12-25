#include "../decomp.h"

/* A warning with a scrolling text. */
GAME_FN(0x474680, THISCALL, uint32_t, WarningWindow_Construct,
        (uint8_t *self, uint32_t p0, uint32_t p1, uint32_t p2, uint32_t p3,
         uint32_t p4, uint32_t x, uint32_t y))
{
    uint32_t *name = STACK_ARGS(uint32_t, 1);   /* a by-value string: p1..p4 */
    uint32_t byval[4], s30[4], s40[4];
    uint32_t a14, a18;
    int32_t width, height;
    uint8_t alloc;

    CALL(Panel_Construct, self);
    CALL(ScrollBar_ConstructBase, self + 0xf0);
    CALL(ImageList_Construct, self + 0x154);
    CALL(Vector_ConstructWithAlloc, self + 0x1d0, &alloc);
    FIELD(uint32_t, self, 0x154) = ADDR(Layout_Vtable);
    FIELD(uint32_t, self, 0xf0) = ADDR(WarningScrollBar_Vtable);

    CALL(Array_ConstructEach, self + 0x1e8, 0xc8, 1, AT_Button_Construct, AT_Button_Destruct);

    FIELD(uint32_t, self, 0x2b4) = ADDR(TextLayoutRef_BaseVtable);
    CALL(SharedRef_InitTextLayout, self + 0x2b8, 0, 0);
    FIELD(uint32_t, self, 0x2b4) = ADDR(TextLayoutRef_Vtable);

    uint8_t *factory = GAME_VAR(uint8_t *, ADDR(TextLayout_Factory));
    uint32_t made = CALL_THIS((*(uint32_t **)factory)[1], factory, s30);
    CALL(SharedRef_Assign, self + 0x2b8, made);

    s30[0] = ADDR(SharedRef_TextLayoutVtable);
    CALL(SharedRef_Release, s30);
    s30[0] = ADDR(BaseRef_Vtable);

    CALL(Surface_Construct, self + 0x2c8);

    FIELD(uint32_t, self, 0) = ADDR(WarningWindow_Vtable);
    FIELD(uint32_t, self, 0x9c) = p0;

    uint32_t second = CALL(String_Construct, s40, STR(0x5ec664, "deck_c/warning.txt"), &p0);
    uint32_t first = CALL(String_Construct, s30, STR(0x5eb5e0, "Mege/y/"), &alloc);
    CALL(String_Concat, byval, first, second);

    uint8_t *view = self + 0x10;
    CALL_THIS((*(uint32_t **)view)[0], view, byval[0], byval[1], byval[2], byval[3]);

    CALL(String_Tidy, s30, 1);
    CALL(String_Tidy, s40, 1);

    FIELD(uint32_t, self, 0xc) = 0xbbb;
    uint8_t *surface = (uint8_t *)CALL(ImageList_Get, view, 0);
    CALL_THIS((*(uint32_t **)surface)[0x38 / 4], surface, &a18, &a14);
    CALL_THIS((*(uint32_t **)(self + 0x2c8))[0x68 / 4], self + 0x2c8, a18, a14, 0);

    p0 = FIELD(uint32_t, self, 0xbc);   /* p0's slot is the frame index from here on */
    uint8_t *source = FIELD(uint8_t *, self, 0x60);
    CALL_THIS((*(uint32_t **)source)[0], source, &p0);
    CALL_THIS((*(uint32_t **)view)[8 / 4], view, p0, 0xffffffff);
    FIELD(uint32_t *, self, 0x38)[p0] = 0;

    uint8_t *frame = *(uint8_t **)(FIELD(uint8_t *, self, 0x70) + p0 * 8 + 4);
    CALL_THIS((*(uint32_t **)frame)[0x38 / 4], frame, &width, &height);

    FIELD(uint32_t, self, 0xa0) = x - (uint32_t)(width / 2);
    FIELD(uint32_t, self, 0xa4) = y - (uint32_t)(height / 2);

    *(uint8_t *)byval = (uint8_t)p1;
    CALL(String_Tidy, byval, 0);
    CALL(String_AssignSub, byval, name, 0, String_NoPosition);
    CALL(WarningWindow_FillText, self, byval[0], byval[1], byval[2], byval[3]);

    uint8_t *str = (uint8_t *)name[1];
    FIELD(uint32_t, self, 0xc0) = 0;
    FIELD(uint32_t, self, 0xc4) = 1;

    if (str != 0) {
        uint8_t c = str[-1];
        if (c == 0 || c == 0xff) {
            CALL(Mem_Free, str - 1);
        } else {
            str[-1] = (uint8_t)(c - 1);
        }
    }

    return (uint32_t)self;
}
