#include "../types/asset_list.h"
#include "../types/game_mouse.h"
#include "../types/side_balance.h"

typedef struct {
    uint8_t unused_00[2];
    uint8_t swap_alloc;
    uint8_t prefix_alloc;
    int32_t width;          /* 0x04 */
    int32_t height;         /* 0x08 */
    uint32_t spill_0c;      /* 0x0c  these three keep temporaries the original writes to its stack */
    uint32_t spill_10;
    uint32_t spill_14;
    String prefix;          /* 0x18 */
    String swap_name;       /* 0x28 */
} ConstructLocals;

static void ConstructNumber(Label *label, uint32_t *label_spill, uint32_t *alloc_spill)
{
    *label_spill = (uint32_t)label;
    CALL(ScreenObject_Construct, label, 1);
    CALL(Surface_Construct, &label->surface);

    label->unknown_ac = 1;
    label->unknown_9c = -1;
    label->unknown_a8 = -1;
    FIELD(uint8_t, label, 0xc0) = 0;
    FIELD(uint8_t, label, 0xc1) = 0;
    FIELD(uint8_t, label, 0xc2) = 0;
    FIELD(uint8_t, label, 0xc3) = 0;
    FIELD(uint8_t, label, 0xc4) = 1;
    FIELD(uint32_t, label, 0xc8) = 0;
    FIELD(uint8_t, label, 0xcd) = 1;
    FIELD(uint8_t, label, 0xce) = 0;
    FIELD(uint8_t, label, 0xd4) = 0;
    FIELD(uint8_t, label, 0xd5) = 1;
    label->base.vtbl = ADDR(Label_Vtable);
    label->y = 0;
    label->x = 0;
    label->scale_y = 0x10000;
    label->scale_x = 0x10000;

    uint32_t users = Label_Users;
    Label_Users = users + 1;
    if (users == 0) {
        uint32_t pictures = CALL(Mem_Alloc, sizeof(Layout));
        *alloc_spill = pictures;
        Label_Pictures = pictures != 0 ? CALL(Layout_Construct, pictures) : 0;
    }

    GameMouse *mouse = Mouse_Object;
    FIELD(uint8_t, label, 0xd6) = 0;
    FIELD(GameMouse *, label, 0xd0) = mouse;
}

/* text is the string passed by value to Label_LoadLayout, alloc its allocator byte */
static void LoadNumberLayout(Label *label, uint32_t *text, uint8_t alloc)
{
    String *path = (String *)text;
    path->alloc = alloc;
    CALL(String_Tidy, path, 0);

    uint32_t length = 0;
    while (SideBalance_FontFile[length] != 0)
        length++;
    CALL(String_AssignN, path, STR(0x5ec3c8, "deck_c/font.txt"), length);
    CALL(Label_LoadLayout, label, text[0], text[1], text[2], text[3]);
}

/* The counter of cards moved between deck and side deck. */
GAME_FN(0x476560, THISCALL, SideBalance *, SideBalance_Construct, (SideBalance *self)) {
    ConstructLocals locals;
    locals.swap_alloc = ORIG_STACK(uint8_t, 0x12);
    locals.prefix_alloc = ORIG_STACK(uint8_t, 0x13);

    locals.spill_10 = (uint32_t)self;
    CALL(ScreenObject_Construct, self, 1);
    locals.spill_0c = (uint32_t)&self->pictures;
    CALL(ImageList_Construct, &self->pictures);
    self->pictures.name.alloc = ORIG_STACK(uint8_t, 0x12);
    CALL(String_Tidy, &self->pictures.name, 0);
    self->pictures.list.vtbl = ADDR(Layout_Vtable);
    self->balance = 0;
    self->previous = 0;
    self->time = 0x100;
    CALL(Array_ConstructEach, self->panels, sizeof(Surface), 3, AT_Surface_Construct, AT_Surface_Destruct);
    self->front = 0;
    self->back = 1;
    ConstructNumber(&self->numbers[0], &locals.spill_0c, &locals.spill_14);
    ConstructNumber(&self->numbers[1], &locals.spill_14, &locals.spill_0c);

    FIELD(uint32_t, self, 0x3f0) = 0;
    FIELD(uint32_t, self, 0x3f4) = 0;
    self->base.vtbl = ADDR(SideBalance_Vtable);

    uint32_t text[4];
    uint32_t swap_path = CALL(String_Construct, &locals.swap_name, STR(0x5ec478, "deck_c/kaban_swap.txt"), &locals.swap_alloc);
    uint32_t prefix_path = CALL(String_Construct, &locals.prefix, STR(0x5eb5e0, "Mege/y/"), &locals.prefix_alloc);
    locals.spill_14 = (uint32_t)text;
    CALL(String_Concat, text, prefix_path, swap_path);
    VCALL(&self->pictures, ASSETLIST_LOAD_FROM_FILE, text[0], text[1], text[2], text[3]);
    CALL(String_Tidy, &locals.prefix, 1);
    CALL(String_Tidy, &locals.swap_name, 1);

    uint32_t mark = CALL(ImageList_Get, &self->pictures, 3);
    VCALL(mark, SURFACE_GET_SIZE, &locals.width, &locals.height);
    VCALL(&self->panels[0], SURFACE_CREATE_CLEARED, locals.width, locals.height, 0);
    VCALL(&self->panels[1], SURFACE_CREATE_CLEARED, locals.width, locals.height, 0);
    VCALL(&self->panels[2], SURFACE_CREATE_CLEARED, locals.width, locals.height, 0);
    CALL(SideBalance_SetPanel, self, 0, 3);

    uint8_t alloc = locals.prefix_alloc;
    locals.spill_14 = (uint32_t)text;
    locals.spill_0c = (uint32_t)text;
    LoadNumberLayout(&self->numbers[0], text, alloc);
    self->numbers[0].x = 800 - locals.width;
    self->numbers[0].y = 210;
    CALL(Label_SetPicture, &self->numbers[0], 0x0c, 0x1a);
    FIELD(uint8_t, &self->numbers[0], 0xd6) = 1;
    self->numbers[0].base.active = 0;

    alloc = locals.prefix_alloc;
    locals.spill_14 = (uint32_t)text;
    LoadNumberLayout(&self->numbers[1], text, alloc);
    self->numbers[1].y = 210;
    self->numbers[1].x = 800 - locals.width;
    self->numbers[1].base.active = 0;

    return self;
}
