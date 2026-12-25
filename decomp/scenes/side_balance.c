/* Counter of cards moved to the side deck */
#include "../types/asset_list.h"
#include "../types/game_mouse.h"
#include "../pictures.h"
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
    label->shown_picture = -1;
    label->shown = -1;
    label->draws_cell = 0;
    label->held = 0;
    label->released = 0;
    label->clicked = 0;
    label->unknown_c4 = 1;
    label->held_step = 0;
    label->takes_left = 1;
    label->takes_right = 0;
    label->centered = 0;
    label->enabled = 1;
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
    label->opaque = 0;
    label->mouse = mouse;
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

GAME_DELETE(0x4769c0, SideBalance_Delete, SideBalance_Destruct)

/* a number label's destructor written out. The last label gets rid of the pictures they share */
static void Label_Destruct(Label *label) {
    label->base.vtbl = ADDR(Label_Vtable);
    if (--Label_Users == 0 && Label_Pictures) {
        VCALL((Layout *)(uintptr_t)Label_Pictures, IMAGELIST_DELETE, 1);
        Label_Pictures = 0;
    }
    CALL(Surface_Destruct, &label->surface);
    CALL(ScreenObject_Destruct, label);
}

static void Name_Free(String *name) {
    char *text = name->text;
    if (text) {
        uint8_t users = text[-1];
        if (users == 0 || users == 0xff)
            CALL(Mem_Free, text - 1);
        else
            text[-1] = users - 1;
    }
    String_Reset(name);
}

static void Layout_Destruct(Layout *layout) {
    Name_Free(&layout->name);

    layout->list.vtbl = ADDR(ImageList_Vtable);
    CALL_THIS(ImageList_Vtable[5], layout, 0x7fffffff);

    Vector *images = &layout->list.images;
    uint32_t first = (uint32_t)(uintptr_t)images->first;
    uint32_t last = (uint32_t)(uintptr_t)images->last;
    uint32_t moved = CALL(Vector8_MoveObjects, last, last, first);
    CALL(OwnVec_DestroyRange, moved, images->last);
    images->last = (uint8_t *)moved;
    for (OwnedPtr *picture = (OwnedPtr *)images->first; picture != (OwnedPtr *)moved; picture++)
        CALL(OwnedPtr_Delete, picture, 0);
    CALL(Mem_Free, images->first);
    images->first = NULL;
    images->last = NULL;
    images->end = NULL;

    CALL(AssetList_Destruct, layout);
}

GAME_FN(0x4769e0, THISCALL, uint32_t, SideBalance_Destruct, (SideBalance *self)) {
    Label_Destruct(&self->numbers[1]);
    Label_Destruct(&self->numbers[0]);
    CALL(Array_DestructEach, self->panels, sizeof(Surface), 3, AT_Surface_Destruct);
    Layout_Destruct(&self->pictures);
    return CALL(ScreenObject_Destruct, self);
}

/* handles a UI event: kind 0 redraws a status panel, kind 1 updates a list entry */
GAME_FN(0x476bb0, THISCALL, uint32_t, SideBalance_SetPanel, (SideBalance *self, uint32_t kind, uint32_t entry)) {
    if (kind == 0) {
        Surface *panel = &self->panels[self->front];
        Surface *picture = (Surface *)CALL(ImageList_Get, &self->pictures.list, entry);
        CALL(Surface_BlitConvert, panel, picture, 0u, 0u, 0u, 0u, 0u);
        if (entry == 2) {
            self->mark0_x = 0x35;
            self->mark0_y = 0x28;
            self->numbers[0].unknown_ac = 1;
            return 0;
        }
        if (entry == 3) {
            self->numbers[0].unknown_ac = 0;
            return 0;
        }
        if (entry == 4) {
            self->mark0_x = 0x35;
            self->mark0_y = 0x97;
            self->numbers[0].unknown_ac = 1;
            return 0;
        }
        return entry - 4;
    }

    if (kind == 1) {
        uint32_t slot = entry;
        void *ref_object = self->pictures.list.ref.obj;
        uint32_t ref_vtable = *(uint32_t *)ref_object;
        CALL_THIS(*(uint32_t *)ref_vtable, ref_object, &slot);
        uint32_t index = slot;
        uint32_t list_vtable = *(uint32_t *)&self->pictures.list;
        CALL_THIS(*(uint32_t *)(list_vtable + SCREEN_OBJECT_UPDATE), &self->pictures.list, index, 0xffffffffu);
        uint32_t *ages = (uint32_t *)FIELD(uint32_t, &self->pictures.list, 0x28);
        ages[slot] = 0;
        OwnedPtr *pictures = (OwnedPtr *)self->pictures.list.images.first;
        Surface *picture = pictures[slot].ptr;
        Surface *panel = &self->panels[self->back];
        CALL(Surface_BlitConvert, panel, picture, 0u, 0u, 0u, 0u, 0u);
        if (entry == 5) {
            self->mark1_x = 0x37;
            self->mark1_y = 0x2d;
            self->numbers[1].unknown_ac = 1;
            return 0;
        }
        if (entry == 6) {
            self->numbers[1].unknown_ac = 0;
            return 0;
        }
        if (entry == 7) {
            self->mark1_x = 0x37;
            self->mark1_y = 0x93;
            self->numbers[1].unknown_ac = 1;
            return 0;
        }
        return entry - 7;
    }

    return kind - 1;
}

/* adds to the balance, and when it moves from zero or below up to zero, resets the panel flip time */
GAME_FN(0x476d20, THISCALL, uint32_t, SideBalance_Add, (SideBalance *self, int32_t delta)) {
    int32_t old = self->balance;
    int32_t sum = old + delta;

    if (sum <= 15) {
        if (old <= 0 && sum >= 0) {
            int32_t front = self->front;
            self->back = front;
            self->front = (front - 1) & 1;

            CALL(SideBalance_SetPanel, self, 0, sum == 0 ? 3 : 2);

            int32_t balance = self->balance;
            CALL(SideBalance_SetPanel, self, 1, balance == 0 ? 6 : 7);
            self->time = 0;
        }

        self->previous = self->balance;
        self->balance = self->balance + delta;
        return (uint32_t)self->balance;
    }

    return (uint32_t)old;
}

/* subtracts from the balance, and when it moves from zero or above down to zero, resets the panel flip time */
GAME_FN(0x476db0, THISCALL, uint32_t, SideBalance_Subtract, (SideBalance *self, int32_t delta)) {
    int32_t cur = self->balance;
    int32_t diff = cur - delta;

    if (diff >= -15) {
        if (cur >= 0 && diff <= 0) {
            self->back = self->front;
            self->front = (self->front - 1) & 1;

            CALL(SideBalance_SetPanel, self, 0, diff == 0 ? 3 : 4);
            int32_t panel_balance = self->balance;
            CALL(SideBalance_SetPanel, self, 1, panel_balance == 0 ? 6 : 5);
            self->time = 0;
        }

        int32_t old_balance = self->balance;
        self->previous = old_balance;
        uint32_t new_balance = (uint32_t)old_balance - (uint32_t)delta;
        self->balance = new_balance;
        return new_balance;
    }

    return (uint32_t)diff;
}

/* shows |balance|-1 and |previous|-1 on the two number labels */
GAME_FN(0x476e40, THISCALL, uint32_t, SideBalance_Update, (SideBalance *self)) {
    int32_t value = self->balance;
    int32_t sign = value >> 31;
    CALL(Label_SetCell, &self->numbers[0], ((value ^ sign) - sign) - 1);

    value = self->previous;
    sign = value >> 31;
    return CALL(Label_SetCell, &self->numbers[1], ((value ^ sign) - sign) - 1);
}

/* how far a panel of the given width is still away, time counts from the start of its slide */
static int32_t SlideOffset(int32_t time, int32_t *width)
{
    int32_t angle = (int32_t)((uint32_t)time << 7) / 10;
    if (angle >= 0x80)
        angle = 0x80;
    int32_t full = *width;
    return (FIELD(int32_t, Math_Cosines, ((angle - 0x80) & 0x1ff) * 4) * full) >> 16;
}

/* has the list load picture number *slot and returns it. loader is pictures->list.ref.obj */
static Surface *LoadPicture(Layout *pictures, void *loader, uint32_t *slot)
{
    VCALL(loader, ASSETLIST_LOAD_FROM_FILE, slot);
    uint32_t number = *slot;
    VCALL(pictures, ASSETLIST_USE, number, 0xffffffff);
    ((int32_t *)((AssetList *)pictures)->age.data)[*slot] = 0;
    return (Surface *)((OwnedPtr *)pictures->list.images.first)[*slot].ptr;
}

/* Draws one of the pictures in the slots around the balance panels. */
static void DrawBalanceSlot(SideBalance *self, uint32_t target, uint32_t *slot, uint32_t number, uint32_t draw,
                            uint32_t x, uint32_t y)
{
    void *loader = self->pictures.list.ref.obj;
    *slot = number;
    Surface *picture = LoadPicture(&self->pictures, loader, slot);
    VCALL(target, draw, picture, x, y, 0, 0, 0);
}

/* Draws the sliding balance panels, their four slots and the balance number. */
GAME_FN(0x476e80, THISCALL, uint32_t, SideBalance_Draw, (SideBalance *self, uint32_t target)) {
    uint8_t *frame = (uint8_t *)guest_frame();
    int32_t *width = (int32_t *)(frame + 0x0c);
    int32_t *height = (int32_t *)(frame + 0x10);
    uint32_t *slot = (uint32_t *)(frame + 0x18);

    int32_t balance = self->balance;
    uint32_t number;
    if (balance > 0)
        number = 2;
    else if (balance < 0)
        number = 4;
    else
        number = 3;
    uint32_t panel = CALL(ImageList_Get, &self->pictures, number);
    VCALL(panel, SURFACE_GET_SIZE, width, height);
    VCALL(&self->panels[0], SURFACE_SET_KEY_FROM_PIXEL, 0, 0);
    VCALL(&self->panels[1], SURFACE_SET_KEY_FROM_PIXEL, 0, 0);

    if (self->previous != 0) {
        int32_t offset = SlideOffset(self->time, width);
        int32_t x = offset - *width + 800;
        VCALL(target, SURFACE_COPY_KEYED, &self->panels[self->back], x, 0x127, 0, 0, 0);
    }
    if (self->balance != 0) {
        int32_t elapsed = self->time - 15;
        int32_t x = 800 - SlideOffset(elapsed > 0 ? elapsed : 0, width);
        VCALL(target, SURFACE_COPY_KEYED, &self->panels[self->front], x, 0x127, 0, 0, 0);
    }

    DrawBalanceSlot(self, target, slot, 9, 0x4c, 0x2ea, 0x139);
    DrawBalanceSlot(self, target, slot, 0xa, 0x4c, 0x2b0, 0x13e);
    DrawBalanceSlot(self, target, slot, 0xb, 0x4c, 0x2b0, 0x1e0);
    DrawBalanceSlot(self, target, slot, 8, SURFACE_COPY_KEYED, 0x2e7, 0x13e);

    if (self->balance != 0) {
        self->numbers[0].x = 0x2f5;
        self->numbers[0].y = 0x153;
        VCALL(&self->numbers[0], SCREEN_OBJECT_DRAW, target);
    }

    if (self->time != 0x100)
        self->time++;
    return self->time;
}
