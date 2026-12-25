#include "../types/image_list.h"
#include "../types/label.h"

/* the tail of Label the header doesn't describe yet (0xb8..0xd7 is the unknown_b8 array) */
typedef struct Label_Extra {
    uint8_t unknown_c0;         /* 0xc0 */
    uint8_t unknown_c1;         /* 0xc1 */
    uint8_t unknown_c2;         /* 0xc2 */
    uint8_t unknown_c3;         /* 0xc3 */
    uint8_t unknown_c4;         /* 0xc4 */
    uint8_t unknown_c5[3];      /* 0xc5 */
    uint32_t unknown_c8;        /* 0xc8 */
    uint8_t unknown_cc;         /* 0xcc */
    uint8_t unknown_cd;         /* 0xcd */
    uint8_t unknown_ce;         /* 0xce */
    uint8_t unknown_cf;         /* 0xcf */
    void *mouse;                /* 0xd0 */
    uint8_t unknown_d4;         /* 0xd4 */
    uint8_t unknown_d5;         /* 0xd5 */
    uint8_t unknown_d6;         /* 0xd6 */
    uint8_t unknown_d7;         /* 0xd7 */
} Label_Extra;

/* initialises an object (vtable Label_Vtable) and lazily creates the shared manager at Label_Pictures */
GAME_FN(0x4638e0, THISCALL, uint32_t *, Label_Construct, (Label *self)) {
    CALL(ScreenObject_Construct, self, 1);
    CALL(Surface_Construct, &self->surface);

    Label_Extra *extra = (Label_Extra *)&self->unknown_b8[8];

    self->unknown_ac = 1;
    self->unknown_9c = -1;
    self->unknown_a8 = -1;
    extra->unknown_c0 = 0;
    extra->unknown_c1 = 0;
    extra->unknown_c2 = 0;
    extra->unknown_c3 = 0;
    extra->unknown_c4 = 1;
    extra->unknown_c8 = 0;
    extra->unknown_cd = 1;
    extra->unknown_ce = 0;
    extra->unknown_d4 = 0;
    extra->unknown_d5 = 1;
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

    extra->mouse = Mouse_Object;
    extra->unknown_d6 = 0;
    return (uint32_t *)self;
}
