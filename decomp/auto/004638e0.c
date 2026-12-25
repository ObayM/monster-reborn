#include "../types/image_list.h"
#include "../types/label.h"

/* initialises an object (vtable Label_Vtable) and lazily creates the shared manager at Label_Pictures */
GAME_FN(0x4638e0, THISCALL, uint32_t *, Label_Construct, (Label *self)) {
    CALL(ScreenObject_Construct, self, 1);
    CALL(Surface_Construct, &self->surface);

    self->unknown_ac = 1;
    self->shown_picture = -1;
    self->shown = -1;
    self->draws_cell = 0;
    self->held = 0;
    self->released = 0;
    self->clicked = 0;
    self->unknown_c4 = 1;
    self->held_step = 0;
    self->takes_left = 1;
    self->takes_right = 0;
    self->centered = 0;
    self->enabled = 1;
    self->base.vtbl = ADDR(Label_Vtable);
    self->y = 0;
    self->x = 0;
    self->scale_y = 0x10000;
    self->scale_x = 0x10000;

    uint32_t old = Label_Users;
    Label_Users = old + 1;
    if (old == 0) {
        uint32_t pictures = CALL(Mem_Alloc, sizeof(Layout));
        if (pictures != 0) {
            Layout *layout = (Layout *)pictures;
            CALL(AssetList_Construct, layout);
            /* the allocator byte the compiler's empty std::allocator left on the stack */
            uint8_t empty_alloc = ORIG_STACK(uint8_t, 0xb);
            layout->list.images.alloc = empty_alloc;
            layout->list.images.first = NULL;
            layout->list.images.last = NULL;
            layout->list.images.end = NULL;
            layout->list.has_load_options = 0;
            layout->list.load_option_c = 0;
            layout->list.load_option_b = 0;
            layout->list.load_option_a = 0;
            layout->name.alloc = empty_alloc;
            String_Reset(&layout->name);
            layout->list.vtbl = ADDR(Layout_Vtable);
        }
        Label_Pictures = pictures;
    }

    self->mouse = Mouse_Object;
    self->opaque = 0;
    return (uint32_t *)self;
}
