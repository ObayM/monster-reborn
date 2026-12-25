#include "../types/panel.h"

/* constructs and lays out the deck filter panel and its seven filter entries */
GAME_FN(0x4621c0, THISCALL, uint32_t *, SortPanel_Construct, (SortPanel *self, uint32_t mouse, uint32_t x, uint32_t y))
{
    uint32_t scratch = mouse;
    uint32_t xSlot = x;
    uint32_t ySlot = y;
    uint32_t filterString[4];
    uint32_t prefixString[4];
    uint32_t fullString[4];
    uint32_t outA, outB;

    CALL(Panel_Construct, self);
    CALL(Array_ConstructEach, self->buttons, 0xc8u, 7u, AT_Button_Construct, AT_Button_Destruct);

    self->panel.base.vtbl = ADDR(SortPanel_Vtable);
    self->panel.mouse = scratch;

    {
        uint8_t emptyAlloc = ORIG_STACK(uint8_t, 0x13);
        uint32_t filter;
        uint32_t prefix;

        /* the filter name is built from a fixed prefix; the strings use the empty allocator byte the
         * original left on its stack, and the mouse slot */
        filter = CALL(String_Construct, filterString, STR(0x5ec3ac, "deck_c/filter.txt"), (uint32_t)&scratch);
        prefix = CALL(String_Construct, prefixString, STR(0x5eb5e0, "Mege/y/"), (uint32_t)&emptyAlloc);

        CALL(String_Concat, fullString, prefix, filter);

        {
            uint32_t vtbl = FIELD(uint32_t, self, 0x10);
            uint32_t loadFn = *(uint32_t *)vtbl;
            CALL_THIS(loadFn, (uint8_t *)self + 0x10, fullString[0], fullString[1], fullString[2], fullString[3]);
        }

        CALL(String_Tidy, prefixString, 1u);
        CALL(String_Tidy, filterString, 1u);
    }

    self->panel.base.layer = 0xbb9u;

    for (int32_t i = 0; i < 7; ++i) {
        uint32_t mouseObj = CALL(Panel_GetMouse, self);
        uint32_t inputRef[4];
        uint32_t file;
        uint8_t *button;

        scratch = (uint32_t)inputRef;
        inputRef[1] = mouseObj;
        inputRef[0] = ADDR(InputRef_Vtable);
        inputRef[3] = 0u;
        inputRef[2] = 0u;

        file = *(uint32_t *)(ADDR(SortPanel_ButtonFiles) + (self->panel.page * 7u + (uint32_t)i) * 4u);
        button = (uint8_t *)self->buttons + (uint32_t)i * 0xc8u;

        CALL(Button_Load, button, file, inputRef[0], inputRef[1], inputRef[2], inputRef[3]);

        button[0x04] = 0u;
        button[0xc5] = 1u;
    }

    self->unknown_66c = 0xffffffffu;
    self->chosen = 0xffffffffu;

    scratch = self->panel.page;

    {
        uint32_t image = FIELD(uint32_t, self, 0x60);
        uint32_t imageVtbl = *(uint32_t *)image;
        uint32_t imageFn = *(uint32_t *)imageVtbl;
        CALL_THIS(imageFn, image, (uint32_t)&scratch);
    }

    {
        uint32_t vtbl = FIELD(uint32_t, self, 0x10);
        uint32_t setPageFn = *(uint32_t *)(vtbl + 8u);
        CALL_THIS(setPageFn, (uint8_t *)self + 0x10, scratch, 0xffffffffu);
    }

    {
        uint32_t counts = FIELD(uint32_t, self, 0x38);
        uint32_t images = FIELD(uint32_t, self, 0x70);
        uint32_t surface;

        *(uint32_t *)(counts + scratch * 4u) = 0u;

        surface = *(uint32_t *)(images + scratch * 8u + 4u);
        CALL_THIS(*(uint32_t *)(*(uint32_t *)surface + 0x38u), surface, (uint32_t)&outA, (uint32_t)&outB);
    }

    self->panel.x = xSlot - (uint32_t)((int32_t)outA / 2);
    self->panel.y = ySlot - (uint32_t)((int32_t)outB / 2);

    CALL(SortPanel_BuildButtons, self);

    self->panel.progress = 0u;
    self->panel.state = 1u;

    scratch = 0u;

    {
        uint32_t image = FIELD(uint32_t, self, 0x150);
        uint32_t imageVtbl = *(uint32_t *)image;
        uint32_t imageFn = *(uint32_t *)imageVtbl;
        CALL_THIS(imageFn, image, (uint32_t)&scratch);
    }

    {
        uint32_t vtbl = FIELD(uint32_t, self, 0x100);
        uint32_t setPageFn = *(uint32_t *)(vtbl + 8u);
        CALL_THIS(setPageFn, (uint8_t *)self + 0x100, scratch, 0xffffffffu);
    }

    {
        uint32_t counts = FIELD(uint32_t, self, 0x128);
        uint32_t images = FIELD(uint32_t, self, 0x160);
        uint32_t surface;

        *(uint32_t *)(counts + scratch * 4u) = 0u;

        surface = *(uint32_t *)(images + scratch * 8u + 4u);
        CALL_THIS(*(uint32_t *)(*(uint32_t *)surface + 0x38u), surface, (uint32_t)&xSlot, (uint32_t)&ySlot);
    }

    {
        uint32_t targetX = FIELD(uint32_t, self, 0x19c) + (uint32_t)((int32_t)xSlot / 2);
        uint32_t targetY = FIELD(uint32_t, self, 0x1a4) + (uint32_t)((int32_t)ySlot / 2);
        CALL(PointerGlide_Start, Pointer_Object, targetX, targetY);
    }

    return (uint32_t *)self;
}
