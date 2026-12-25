#include "../types/card_info.h"
#include "../types/tutorial.h"

static inline void Layout_Construct(Layout *layout, uint8_t name_alloc) {
    CALL(AssetList_Construct, layout);
    layout->list.vtbl = ADDR(ImageList_BaseVtable);
    CALL(Vector_Construct, &layout->list.images);
    layout->list.vtbl = ADDR(ImageList_Vtable);
    layout->list.has_load_options = 0;
    layout->list.load_option_c = 0;
    layout->list.load_option_b = 0;
    layout->list.load_option_a = 0;
    layout->name.alloc = name_alloc;
    CALL(String_Tidy, &layout->name, 0);
    layout->list.vtbl = ADDR(Layout_Vtable);
}

/* loads from a file, the name is passed by value */
static inline void Layout_Load(Layout *layout, const uint32_t *name) {
    VCALL(layout, 0, name[0], name[1], name[2], name[3]);
}

/* lets go of a name's text */
static inline void Name_Release(char *text) {
    if (!text) return;
    uint8_t users = text[-1];
    if (users == 0 || users == 0xff) CALL(Mem_Free, text - 1);
    else text[-1] = users - 1;
}

GAME_FN(0x48c1b0, THISCALL, uint32_t, Balloon_Construct, (Balloon *self)) {
    /* the empty allocators, whatever is on the original's stack */
    uint8_t name_alloc = ORIG_STACK(uint8_t, 0x12);
    uint8_t prefix_alloc = ORIG_STACK(uint8_t, 0x13);

    CALL(ScreenObject_Construct, self, 1);
    self->cursor_frame = 0;
    Layout_Construct(&self->pictures, name_alloc);

    TextLayoutRef *text = (TextLayoutRef *)self->text_layout;
    text->layout.obj = NULL;
    text->layout.vtbl = ADDR(SharedRef_TextLayoutVtable);
    text->layout.prev = NULL;
    text->layout.next = NULL;
    text->vtbl = ADDR(TextLayoutRef_Vtable);

    /* a text layout of its own, from the factory */
    SharedRef made;
    uint32_t result = VCALL(TextLayout_Factory, 4, &made);
    CALL(SharedRef_Assign, &text->layout, result);
    made.vtbl = ADDR(SharedRef_TextLayoutVtable);
    CALL(SharedRef_Release, &made);
    made.vtbl = ADDR(BaseRef_Vtable);

    self->vtbl = ADDR(Balloon_Vtable);
    FIELD(uint32_t, self, 0x0c) = 0x701;        /* the ScreenObject's layer */

    String name, prefix;
    uint32_t path[4];
    uint32_t name_string = CALL(String_Construct, &name, STR(0x5ec808, "tutorial/popup.txt"), (uint32_t)&name_alloc);
    uint32_t prefix_string = CALL(String_Construct, &prefix, STR(0x5eb5e0, "Mege/y/"), (uint32_t)&prefix_alloc);
    CALL(String_Concat, path, prefix_string, name_string);
    Layout_Load(&self->pictures, path);
    CALL(String_Tidy, &prefix, 1);
    Name_Release(name.text);

    self->active = 0;
    self->option_11 = 0;
    return (uint32_t)self;
}
