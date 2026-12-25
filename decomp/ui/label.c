/* Small picture that can show a number */
#include "../types/asset_list.h"
#include "../types/image_list.h"
#include "../types/label.h"
#include "../pictures.h"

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

/* destructor: resets vtable, releases a global singleton when the refcount hits zero, destroys members */
GAME_FN(0x463a40, THISCALL, uint32_t, Label_Destruct, (Label *self)) {
    self->base.vtbl = ADDR(Label_Vtable);
    Label_Users = Label_Users - 1;
    if (Label_Users == 0 && Label_Pictures != 0) {
        uint32_t pictures = Label_Pictures;
        VCALL(pictures, IMAGELIST_DELETE, 1);
        Label_Pictures = 0;
    }
    CALL(Surface_Destruct, &self->surface);
    return CALL(ScreenObject_Destruct, self);
}

static void ReleaseStringRef(uint8_t *p)
{
    if (p != 0) {
        uint8_t *hdr = p - 1;
        uint8_t c = *hdr;
        if (c == 0 || c == 0xff) {
            CALL(Mem_Free, hdr);
        } else {
            *hdr = (uint8_t)(c - 1);
        }
    }
}

/* builds "Mege/y/" + path, passes it to a virtual method, then calls Label_SetPicture */
GAME_FN(0x463ac0, THISCALL, void, Label_LoadLayout,
        (uint32_t self, uint32_t path_alloc, uint8_t *path, uint32_t path_length, uint32_t path_room))
{
    uint32_t full_path[4] = { 0, 0, 0, 0 };
    uint8_t *base = (uint8_t *)guest_frame();
    const char *text;
    uint32_t pictures, path_copy, prefix, vtbl, fn;
    uint32_t full_alloc, full_text, full_length, full_room;
    uint32_t old_prefix_text, old_path_text;

    *(uint32_t *)(base + 0x14) = self;
    text = path ? (const char *)path : (const char *)ADDR(String_Empty);
    pictures = Label_Pictures;

    path_copy = CALL(String_Construct, base + 0x2c, text, base + 0x12);
    prefix = CALL(String_Construct, base + 0x1c, (const char *)STR(0x5eb5e0, "Mege/y/"), base + 0x13);

    *(uint32_t *)(base + 0x18) = (uint32_t)(base - 0x10);
    CALL(String_Concat, (uint8_t *)full_path, prefix, path_copy);

    full_alloc = full_path[0];
    full_text = full_path[1];
    full_length = full_path[2];
    full_room = full_path[3];

    vtbl = *(uint32_t *)pictures;
    fn = *(uint32_t *)vtbl;
    CALL_THIS(fn, pictures, full_alloc, full_text, full_length, full_room);

    old_prefix_text = *(uint32_t *)(base + 0x20);
    ReleaseStringRef((uint8_t *)old_prefix_text);
    old_path_text = *(uint32_t *)(base + 0x30);
    *(uint32_t *)(base + 0x20) = 0;
    *(uint32_t *)(base + 0x24) = 0;
    *(uint32_t *)(base + 0x28) = 0;
    ReleaseStringRef((uint8_t *)old_path_text);

    CALL(Label_SetPicture, *(uint32_t *)(base + 0x14), 0, 0);
    ReleaseStringRef(path);
}

GAME_DELETE(0x463be0, Label_Delete, Label_Destruct)

/* what the input object is asked to fill in, in this function's stack frame */
typedef struct ClickFrame {
    uint8_t unknown_00[8];
    uint8_t pressed_left;       /* 0x08 */
    uint8_t pressed_right;      /* 0x09 */
    uint8_t released_left;      /* 0x0a */
    uint8_t released_right;     /* 0x0b */
    int32_t pointer_y;          /* 0x0c */
    int32_t pointer_x;          /* 0x10 */
    int32_t cell_left;          /* 0x14 */
    int32_t cell_top;           /* 0x18 */
} ClickFrame;

/* Tracks the pointer and clicks. */
GAME_FN(0x46f7d0, THISCALL, void, Label_Update, (Label *self)) {
    if (self->draws_cell == 0)
        return;
    if (self->enabled == 0)
        return;

    ClickFrame *frame = (ClickFrame *)guest_frame();
    VCALL(self->mouse, 0x04, &frame->pointer_x, &frame->pointer_y);
    int32_t x = ORIG_STACK(int32_t, 0x10);
    int32_t y = ORIG_STACK(int32_t, 0x0c);

    uint8_t pointed = 0;
    if (x > self->x && x < self->x + self->cell_width &&
        y > self->y && y < self->y + self->cell_height) {
        self->pointed = 1;
        CALL(Label_GetCellRect, self, self->shown, &frame->cell_left);
        Surface *picture = (Surface *)CALL(ImageList_Get, Label_Pictures, self->picture);
        uint32_t vtbl = picture->vtbl;
        CALL_THIS(FIELD(uint32_t, vtbl, SURFACE_HAS_ALPHA), picture);
        int32_t at_y = ORIG_STACK(int32_t, 0x18) - self->y + y;
        int32_t at_x = ORIG_STACK(int32_t, 0x14) - self->x + x;
        pointed = CALL_THIS(FIELD(uint32_t, vtbl, SURFACE_GET_PIXEL_OPACITY), picture, at_x, at_y) != 0;
    } else {
        self->pointed = 0;
    }

    VCALL(self->mouse, 0x14, &frame->pressed_left, &frame->pressed_right);
    VCALL(self->mouse, 0x30, &frame->released_left, &frame->released_right);

    uint8_t watch_left = self->takes_left;
    uint8_t pressed_left = frame->pressed_left;
    self->clicked = 0;
    int pressed = (watch_left & pressed_left) != 0 || (frame->pressed_right & self->takes_right) != 0;
    int released = (frame->released_left & watch_left) != 0
        || (frame->released_right & self->takes_right) != 0;
    self->released = released;

    if (pressed && pointed)
        self->held = 1;
    if (pointed) {
        if (!released)
            return;
        if (self->held == 0)
            return;
        self->clicked = 1;
    }
    self->held = 0;
}

/* Computes the pixel rect of one cell of the label's picture; index -1 means 10. */
GAME_FN(0x46f970, THISCALL, void, Label_GetCellRect, (Label *self, int32_t index, uint32_t *out)) {
    if (index == -1) {
        index = 10;
    }
    out[0] = self->cell_width * (uint32_t)index;
    out[2] = (uint32_t)(index + 1) * self->cell_width;
    out[1] = 0;
    out[3] = self->cell_height;
}

/* this function's stack frame. The second word is a height for the centered label, the picture number otherwise */
typedef struct DrawFrame {
    uint8_t unknown_00[0x10];
    uint32_t number;            /* 0x10  the picture, or the surface's height */
    int32_t width;              /* 0x14 */
    int32_t left;               /* 0x18  the cell of the strip */
    int32_t top;                /* 0x1c */
    int32_t right;              /* 0x20 */
    int32_t bottom;             /* 0x24 */
} DrawFrame;

static uint32_t half_signed(uint32_t v) {
    uint32_t t = v + (v >> 31);
    return (t >> 1) | (t & 0x80000000u);
}

/* Draws the label on the target: a cell of a picture strip from the shared pictures, or its own surface,
 * moved over by half its size when asked. */
GAME_FN(0x46f9b0, THISCALL, uint32_t, Label_Draw, (Label *self, uint32_t target)) {
    DrawFrame *frame = (DrawFrame *)guest_frame();

    if (self->draws_cell != 0) {
        uint32_t cell = self->held * self->held_step + self->shown;
        if (cell == 0xffffffff)
            cell = 10;

        uint32_t cell_width = self->cell_width;
        uint32_t next = cell + 1;
        uint32_t pictures = Label_Pictures;
        frame->top = 0;
        frame->left = cell_width * cell;
        frame->right = cell_width * next;
        frame->bottom = self->cell_height;

        uint8_t opaque = self->opaque;
        frame->number = self->picture;

        VCALL(FIELD(uint32_t, pictures, 0x50), 0, &frame->number);
        uint32_t picture = frame->number;
        VCALL(pictures, ASSETLIST_USE, picture, 0xffffffff);
        uint32_t used = frame->number;
        uint32_t ages = FIELD(uint32_t, pictures, 0x28);
        FIELD(uint32_t, ages + used * 4, 0) = 0;

        uint32_t vtbl = FIELD(uint32_t, target, 0);
        uint32_t x = self->x;
        uint32_t y = self->y;
        uint32_t shown = frame->number;
        uint32_t images = FIELD(uint32_t, pictures, 0x60);
        uint32_t strip = FIELD(uint32_t, images + shown * 8 + 4, 0);
        return CALL_THIS(FIELD(uint32_t, vtbl + (opaque != 0 ? SURFACE_DRAW : SURFACE_COPY_KEYED), 0), target,
                         strip, x, y, &frame->left, 0, 0);
    }

    if (self->centered != 0) {
        Surface *surface = &self->surface;
        VCALL(surface, SURFACE_GET_SIZE, &frame->width, &frame->number);

        uint8_t opaque = self->opaque;
        uint32_t vtbl = FIELD(uint32_t, target, 0);
        uint32_t width = frame->width;
        uint32_t height = frame->number;
        uint32_t x = self->offset_x + self->x + half_signed(width);
        uint32_t y = self->offset_y + self->y + half_signed(height);
        return CALL_THIS(FIELD(uint32_t, vtbl + (opaque != 0 ? SURFACE_DRAW : SURFACE_COPY_KEYED), 0), target,
                         surface, x, y, 0, &self->scale_x, 0);
    }

    uint32_t vtbl = FIELD(uint32_t, target, 0);
    uint32_t draw = FIELD(uint32_t, vtbl + (self->opaque != 0 ? SURFACE_DRAW : SURFACE_COPY_KEYED), 0);
    return CALL_THIS(draw, target, &self->surface, self->x, self->y, 0, 0, 0);
}

/* draws the number on the label's surface out of the digit strip, unless it already shows it. Cell 10 is for
 * anything that is not a digit. The format string is released */
GAME_FN(0x46fc10, THISCALL, void, Label_SetNumber,
    (Label *self, uint32_t format_alloc, const char *format, int32_t redraw, uint32_t format_room, int32_t value)) {
    if (value == self->shown) {
        CALL(String_Tidy, (uint32_t)STACK_ARGS(uint32_t, 0), 1);
        return;
    }
    if (redraw != 0) {
        char text[64];
        uint32_t letter = (uint32_t)value;
        int32_t cell[4];
        uint32_t number;
        Surface *surface = &self->surface;
        uint32_t x = 0;
        const char *from;
        uint32_t length;
        char *at;

        self->shown = value;
        from = format;
        if (from == 0)
            from = (const char *)ADDR(String_Empty);
        CALL(Sprintf_Format, text, from, value);
        length = 0;
        if (text[0] != 0) {
            const char *next = text + 1;
            char c;
            do {
                c = *next;
                length++;
                next++;
            } while (c != 0);
        }
        VCALL(surface, SURFACE_CREATE_CLEARED, self->cell_width * length, self->cell_height, 0);

        if (text[0] != 0) {
            at = text;
            do {
                int32_t digit;
                if (*at == ' ') {
                    digit = -1;
                } else {
                    *(char *)&letter = *at;
                    digit = (int32_t)CALL(Atoi_Wrapper, &letter);
                }
                if (digit == -1)
                    digit = 10;

                uint32_t pictures = Label_Pictures;
                uint32_t width = self->cell_width;
                cell[1] = 0;
                cell[0] = (int32_t)(width * (uint32_t)digit);
                cell[2] = (int32_t)((uint32_t)(digit + 1) * width);
                cell[3] = self->cell_height;
                number = self->picture;
                VCALL(FIELD(uint32_t, pictures, 0x50), 0, &number);
                VCALL(pictures, ASSETLIST_USE, number, 0xffffffff);
                FIELD(uint32_t, FIELD(uint32_t, pictures, 0x28), number * 4) = 0;
                CALL(Surface_BlitConvert, surface,
                     FIELD(uint32_t, FIELD(uint32_t, pictures, 0x60), number * 8 + 4), x, 0, cell, 0, 0);
                x += self->cell_width;
                at++;
            } while (*at != 0);
        }
        surface->keep_pixels = 1;
        VCALL(surface, SURFACE_SET_KEY_FROM_PIXEL, 0, 0);
    }
    if (format != 0) {
        uint8_t users = FIELD(uint8_t, format, -1);
        if (users == 0 || users == 0xff)
            CALL(Mem_Free, format - 1);
        else
            FIELD(uint8_t, format, -1) = (uint8_t)(users - 1);
    }
}

/* shows a cell of the digit strip on the label, redrawn only when it or the strip changed */
GAME_FN(0x46fe30, THISCALL, void, Label_SetCell, (Label *self, int32_t cell)) {
    if (self->draws_cell != 0) {
        self->shown = cell;
        return;
    }
    if (cell == self->shown && self->shown_picture == self->picture)
        return;

    Surface *surface = &self->surface;
    uint32_t vtbl = surface->vtbl;
    uint32_t *number = (uint32_t *)((uint8_t *)guest_frame() + 0x1c);
    int32_t rect[4];

    self->shown_picture = self->picture;
    self->shown = cell;
    CALL_THIS(FIELD(uint32_t, vtbl, SURFACE_CREATE_CLEARED), surface,
              self->cell_width, self->cell_height, 0);

    int32_t digit = cell;
    if (digit == -1)
        digit = 10;
    int32_t width = self->cell_width;
    uint32_t pictures = Label_Pictures;
    rect[0] = width * digit;
    rect[1] = 0;
    rect[2] = width * (digit + 1);
    rect[3] = self->cell_height;
    *number = self->picture;

    VCALL(FIELD(uint32_t, pictures, 0x50), 0, number);
    VCALL(pictures, ASSETLIST_USE, *number, 0xffffffff);
    FIELD(uint32_t *, pictures, 0x28)[*number] = 0;
    uint32_t strip = FIELD(uint32_t, FIELD(uint32_t, pictures, 0x60), *number * 8 + 4);
    CALL(Surface_BlitConvert, surface, strip, 0, 0, rect, 0, 0);
    surface->keep_pixels = 1;
    VCALL(surface, SURFACE_SET_KEY_FROM_PIXEL, 0, 0);
}

/* the picture registry behind Label_Pictures: a lookup object that turns an index into a slot,
 * a state flag per slot and one surface per slot */
typedef struct PictureRegistry {
    uint32_t vtbl;              /* 0x00 */
    uint8_t unknown_04[0x24];   /* 0x04 */
    uint32_t *states;           /* 0x28 */
    uint8_t unknown_2c[0x24];   /* 0x2c */
    void *lookup;               /* 0x50 */
    uint8_t unknown_54[0x0c];   /* 0x54 */
    struct PictureEntry { uint32_t unknown_00; Surface *surface; } *entries; /* 0x60 */
} PictureRegistry;

/* looks up the entry for an index, clears it, and stores the result in the label */
GAME_FN(0x46ff50, THISCALL, uint32_t, Label_SetPicture, (Label *self, int32_t idx, int32_t flag)) {
    PictureRegistry *registry = (PictureRegistry *)Label_Pictures;
    int32_t slot = idx;
    int32_t width, height;

    VCALL(registry->lookup, 0x00, &slot);
    VCALL(registry, 0x08, slot, 0xffffffff);
    registry->states[slot] = 0;

    VCALL(registry->entries[slot].surface, SURFACE_GET_SIZE, &width, &height);

    if (flag != 0) {
        self->cell_width = flag;
        self->cell_height = height;
        self->picture = idx;
        return (uint32_t)height;
    }
    self->picture = idx;
    self->cell_width = width / 11;
    self->cell_height = height;
    return (uint32_t)width * 0x2e8ba2e9;
}
