#include "../types/image_list.h"
#include "../types/label.h"

/* initialises an object (vtable Label_Vtable) and lazily creates the shared manager at Label_Pictures */
GAME_FN(0x4638e0, THISCALL, uint32_t *, Label_Construct, (Label *self)) {
    CALL(ScreenObject_Construct, self, 1);
    CALL(Surface_Construct, &self->surface);

    self->unknown_ac = 1;
    self->unknown_9c = -1;
    self->unknown_a8 = -1;
    FIELD(uint8_t,  self, 0xc0) = 0;
    FIELD(uint8_t,  self, 0xc1) = 0;
    FIELD(uint8_t,  self, 0xc2) = 0;
    FIELD(uint8_t,  self, 0xc3) = 0;
    FIELD(uint8_t,  self, 0xc4) = 1;
    FIELD(uint32_t, self, 0xc8) = 0;
    FIELD(uint8_t,  self, 0xcd) = 1;
    FIELD(uint8_t,  self, 0xce) = 0;
    FIELD(uint8_t,  self, 0xd4) = 0;
    FIELD(uint8_t,  self, 0xd5) = 1;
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
            uint8_t b = ORIG_STACK(uint8_t, 0xb);
            layout->list.images.alloc = b;
            layout->list.images.first = NULL;
            layout->list.images.last = NULL;
            layout->list.images.end = NULL;
            layout->list.has_load_options = 0;
            layout->list.load_option_c = 0;
            layout->list.load_option_b = 0;
            layout->list.load_option_a = 0;
            layout->name.alloc = b;
            layout->name.text = NULL;
            layout->name.length = 0;
            layout->name.room = 0;
            layout->list.vtbl = ADDR(Layout_Vtable);
        }
        Label_Pictures = pictures;
    }

    FIELD(uint32_t, self, 0xd0) = (uint32_t)Mouse_Object;
    FIELD(uint8_t,  self, 0xd6) = 0;
    return (uint32_t *)self;
}
