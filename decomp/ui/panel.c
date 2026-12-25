/* Draggable sliding window with buttons */
#include "../types/panel.h"
#include "../pictures.h"
#include "../types/surface.h"

/* sets a one-time flag, then does what comes after it at Panel_RegisterExit */
GAME_FN(0x461450, CDECLCALL, uint32_t, Panel_StaticInit, (void)) {
    if (!(StaticInit_Guard & 1)) StaticInit_Guard |= 1;
    guest_shift(4);   /* a jmp */
    return CALL(Panel_RegisterExit);
}

/* static initializer: registers Static_DoNothing as an atexit/onexit callback */
GAME_FN(0x461470, CDECLCALL, uint32_t, Panel_RegisterExit, (void)) {
    return CALL(Exit_Register, AT_Static_DoNothing);
}

/* constructs a panel and its picture list, and remembers the current mouse position as the exit point */
GAME_FN(0x461480, THISCALL, uint8_t *, Panel_Construct, (Panel *self)) {
    uint8_t uninit_byte = ORIG_STACK(uint8_t, 0xf);
    uint32_t mouse_x = 0, mouse_y = 0;
    Layout *pictures = &self->pictures;

    CALL(ScreenObject_Construct, self, 1);
    CALL(AssetList_Construct, pictures);
    pictures->list.vtbl = ADDR(ImageList_BaseVtable);
    CALL(Vector_Construct, &pictures->list.images);
    pictures->list.vtbl = ADDR(ImageList_Vtable);
    pictures->list.has_load_options = 0;
    pictures->list.load_option_c = 0;
    pictures->list.load_option_b = 0;
    pictures->list.load_option_a = 0;
    pictures->name.alloc = uninit_byte;
    CALL(String_Tidy, &pictures->name, 0);
    pictures->list.vtbl = ADDR(Layout_Vtable);
    self->dragging = 0;
    self->page = 0;
    self->progress = 0x80;
    self->state = PANEL_HIDDEN;
    self->unknown_c8 = 1;
    self->idle_frames = 0x3e8;
    self->unknown_d8 = 0;
    self->unknown_d9 = 0;
    self->buttons.alloc = uninit_byte;
    self->buttons.first = 0;
    self->buttons.last = 0;
    self->buttons.end = 0;
    self->draw_style = 0;
    self->base.vtbl = ADDR(Panel_Vtable);
    self->drag_y = 0;
    self->drag_x = 0;
    uint32_t mouse = (uint32_t)Mouse_Object;
    CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, mouse, 0), 0x04), mouse, &mouse_x, &mouse_y);
    self->return_x = mouse_x;
    self->return_y = mouse_y;
    return (uint8_t *)self;
}

GAME_DELETE(0x4615b0, Panel_Delete, UiObject_Destruct)

/* adds a value to the panel's button list, wrapped in a freshly allocated node */
GAME_FN(0x4615d0, THISCALL, void, Panel_AddButton, (Panel *self, uint32_t value)) {
    uint32_t *node = (uint32_t *)CALL(Mem_Alloc, 4);
    if (node) {
        *node = value;
        CALL(Vector_PushNumberRef, &self->buttons, (uint32_t)node);
        return;
    }
    CALL(Vector_PushNumberRef, &self->buttons, 0);
}

/* Moves the pointer to the button after the pointed-at one, wrapping around, or resets the first button's picture selection. */
static uint32_t Read32(uint32_t address) { return *(uint32_t *)address; }

static void Write32(uint32_t address, uint32_t value) { *(uint32_t *)address = value; }

static uint8_t Read8(uint32_t address) { return *(uint8_t *)address; }

GAME_FN(0x461610, THISCALL, void, Panel_PointAtNextButton, (uint32_t self))
{
    uint32_t slots = Read32(self + 0xe0);
    if (slots == 0)
        return;
    if (((Read32(self + 0xe4) - slots) & 0xfffffff0u) == 0)
        return;
    uint32_t slots_end = Read32(self + 0xe4);
    uint32_t slot = slots;

    while (slot != slots_end) {
        uint32_t button = Read32(Read32(slot + 4));
        if (Read8(button + 0xbc) != 0) {
            uint32_t next_slot = slot + 0x10;
            if (next_slot == slots_end) {
                uint32_t first_button = Read32(Read32(slots + 4));
                uint32_t width, height;
                uint32_t surface = CALL(ImageList_Get, first_button + 0x10, 0);
                uint32_t vtbl = Read32(surface);
                CALL_THIS(Read32(vtbl + 0x38), surface, (uint32_t)&width, (uint32_t)&height);
                uint32_t x = Read32(first_button + 0xac) + (uint32_t)((int32_t)width / 2);
                uint32_t y = Read32(first_button + 0xb4) + (uint32_t)((int32_t)height / 2);
                CALL(PointerGlide_Start, Pointer_Object, x, y);
                return;
            } else {
                uint32_t neighbor_button = Read32(Read32(next_slot + 4));
                uint32_t width, height;
                uint32_t surface = CALL(ImageList_Get, neighbor_button + 0x10, 0);
                uint32_t vtbl = Read32(surface);
                CALL_THIS(Read32(vtbl + 0x38), surface, (uint32_t)&width, (uint32_t)&height);
                uint32_t x = Read32(neighbor_button + 0xac) + (uint32_t)((int32_t)width / 2);
                uint32_t y = Read32(neighbor_button + 0xb4) + (uint32_t)((int32_t)height / 2);
                CALL(PointerGlide_Start, Pointer_Object, x, y);
                return;
            }
        }
        slot += 0x10;
    }

    {
        uint32_t first_button = Read32(Read32(slots + 4));
        uint32_t layout = first_button + 0x10;
        uint32_t current_page = 0, width, height;
        uint32_t pager = Read32(first_button + 0x60);
        CALL_THIS(Read32(Read32(pager)), pager, (uint32_t)&current_page);
        uint32_t page = current_page;
        uint32_t layout_vtbl = Read32(layout);
        CALL_THIS(Read32(layout_vtbl + 0x8), layout, page, 0xffffffffu);
        uint32_t page_flags = Read32(layout + 0x28);
        Write32(page_flags + page * 4, 0);
        uint32_t images = Read32(layout + 0x60);
        uint32_t surface = Read32(images + page * 8 + 4);
        uint32_t vtbl = Read32(surface);
        CALL_THIS(Read32(vtbl + 0x38), surface, (uint32_t)&width, (uint32_t)&height);
        uint32_t x = Read32(first_button + 0xac) + (uint32_t)((int32_t)width / 2);
        uint32_t y = Read32(first_button + 0xb4) + (uint32_t)((int32_t)height / 2);
        CALL(PointerGlide_Start, Pointer_Object, x, y);
    }
}

static uint32_t Panel_Word(uint32_t addr) {
    return FIELD(uint32_t, addr, 0);
}

/* moves the pointer to the button before the pointed one, wrapping to the last. With none pointed at, to the first */
GAME_FN(0x461780, THISCALL, void, Panel_PointAtPrevButton, (Panel *self)) {
    uint32_t index, width, height;

    uint32_t start = (uint32_t)self->buttons.first;
    if (!start) {
        return;
    }
    uint32_t end = (uint32_t)self->buttons.last;
    if (!((end - start) & 0xfffffff0u)) {
        return;
    }

    uint32_t cur = start;
    if (cur != end) {
        for (;;) {
            uint32_t pointed = Panel_Word(Panel_Word(cur + 4));
            if (((Button *)pointed)->pointed_at) {
                if (cur == start) {
                    Button *button = (Button *)Panel_Word(Panel_Word(end - 0xc));
                    uint32_t picture = CALL(ImageList_Get, &button->pictures, 0);
                    VCALL(picture, SURFACE_GET_SIZE, &width, &index);
                    uint32_t x = button->x + (int32_t)width / 2;
                    uint32_t y = button->y + (int32_t)index / 2;
                    CALL(PointerGlide_Start, Pointer_Object, x, y);
                    return;
                } else {
                    Button *button = (Button *)Panel_Word(Panel_Word(cur - 0xc));
                    uint32_t picture = CALL(ImageList_Get, &button->pictures, 0);
                    VCALL(picture, SURFACE_GET_SIZE, &index, &width);
                    uint32_t x = button->x + (int32_t)index / 2;
                    uint32_t y = button->y + (int32_t)width / 2;
                    CALL(PointerGlide_Start, Pointer_Object, x, y);
                    return;
                }
            }
            cur += sizeof(SharedRef);
            if (cur == end) {
                break;
            }
        }
    }

    uint32_t holder = Panel_Word(start + 4);
    index = 0;
    Button *button = (Button *)Panel_Word(holder);
    void *shared = button->pictures.list.ref.obj;
    VCALL(shared, 0x00, &index);
    VCALL(&button->pictures, 0x08, index, 0xffffffff);
    FIELD(uint32_t *, &button->pictures, 0x28)[index] = 0;
    void *picture = ((OwnedPtr *)button->pictures.list.images.first)[index].ptr;
    VCALL(picture, SURFACE_GET_SIZE, &width, &height);
    uint32_t x = button->x + (int32_t)width / 2;
    uint32_t y = button->y + (int32_t)height / 2;
    CALL(PointerGlide_Start, Pointer_Object, x, y);
}

/* While the panel is dragged, reports the mouse position plus the drag offset, otherwise its own position. */
GAME_FN(0x4618f0, THISCALL, void, Panel_GetPosition, (Panel *self, uint32_t *outX, uint32_t *outY)) {
    uint8_t *frame = (uint8_t *)guest_frame();
    if (!self->dragging) {
        *outX = self->x;
        *outY = self->y;
        return;
    }
    uint8_t *mouse = (uint8_t *)self->mouse;
    uint32_t *mouse_vtbl = *(uint32_t **)mouse;
    CALL_THIS(mouse_vtbl[1], mouse, (uint32_t *)(frame + 0x4), (uint32_t *)(frame + 0x8));
    *outX = self->drag_x + *(uint32_t *)(frame + 0x4);
    *outY = self->drag_y + *(uint32_t *)(frame + 0x8);
}

/* Reports the point in the middle of the panel's current picture. */
GAME_FN(0x461960, THISCALL, void, Panel_GetCenter, (Panel *self, uint32_t *outX, uint32_t *outY)) {
    uint8_t *frame = (uint8_t *)guest_frame();
    uint32_t *index = (uint32_t *)(frame + 0x0c);
    uint32_t *width = (uint32_t *)(frame + 0x10);
    uint32_t *height = (uint32_t *)(frame + 0x14);
    Layout *pictures = &self->pictures;

    uint8_t *shared = (uint8_t *)pictures->list.ref.obj;
    *index = 0;
    uint32_t *shared_vtbl = *(uint32_t **)shared;
    CALL_THIS(shared_vtbl[0], shared, index);

    uint32_t slot = *index;
    uint32_t *pictures_vtbl = *(uint32_t **)pictures;
    CALL_THIS(pictures_vtbl[2], pictures, slot, 0xffffffff);

    uint32_t *entries = FIELD(uint32_t *, pictures, 0x28);
    entries[*index] = 0;

    OwnedPtr *images = (OwnedPtr *)pictures->list.images.first;
    uint8_t *picture = (uint8_t *)images[*index].ptr;
    uint32_t *picture_vtbl = *(uint32_t **)picture;
    CALL_THIS(picture_vtbl[14], picture, width, height);

    CALL(Panel_GetPosition, self, outX, outY);

    uint32_t picture_width = *width;
    uint32_t x = *outX;
    uint32_t picture_height = *height;
    *outX = x + (uint32_t)((int32_t)picture_width / 2);
    uint32_t y = *outY;
    *outY = y + (uint32_t)((int32_t)picture_height / 2);
}

/* Returns whether the mouse points inside the panel's current picture. */
GAME_FN(0x4619f0, THISCALL, uint32_t, Panel_HitTest, (Panel *self)) {
    uint8_t *frame = (uint8_t *)guest_frame();
    uint32_t *index = (uint32_t *)(frame + 0x08);
    uint32_t *pos_x = (uint32_t *)(frame + 0x0c);
    uint32_t *mouse_x = (uint32_t *)(frame + 0x10);
    uint32_t *width = (uint32_t *)(frame + 0x14);
    uint32_t *pos_y = (uint32_t *)(frame + 0x18);
    uint32_t *mouse_y = (uint32_t *)(frame + 0x1c);
    uint32_t *height = (uint32_t *)(frame + 0x20);
    Layout *pictures = &self->pictures;

    uint8_t *shared = (uint8_t *)pictures->list.ref.obj;
    *index = self->page;
    uint32_t *shared_vtbl = *(uint32_t **)shared;
    CALL_THIS(shared_vtbl[0], shared, index);

    uint32_t slot = *index;
    uint32_t *pictures_vtbl = *(uint32_t **)pictures;
    CALL_THIS(pictures_vtbl[2], pictures, slot, 0xffffffff);

    uint32_t *entries = FIELD(uint32_t *, pictures, 0x28);
    entries[*index] = 0;

    OwnedPtr *images = (OwnedPtr *)pictures->list.images.first;
    uint8_t *picture = (uint8_t *)images[*index].ptr;
    uint32_t *picture_vtbl = *(uint32_t **)picture;
    CALL_THIS(picture_vtbl[14], picture, width, height);

    CALL(Panel_GetPosition, self, pos_x, pos_y);

    uint8_t *mouse = (uint8_t *)self->mouse;
    uint32_t *mouse_vtbl = *(uint32_t **)mouse;
    CALL_THIS(mouse_vtbl[1], mouse, mouse_x, mouse_y);

    uint32_t left = *pos_x;
    uint32_t point_x = *mouse_x;
    if ((int32_t)left >= (int32_t)point_x)
        return left & 0xffffff00u;

    uint32_t right_x = left + *width;
    if ((int32_t)right_x <= (int32_t)point_x)
        return right_x & 0xffffff00u;

    uint32_t top = *pos_y;
    uint32_t point_y = *mouse_y;
    if ((int32_t)top >= (int32_t)point_y)
        return top & 0xffffff00u;

    uint32_t bottom_y = top + *height;
    if ((int32_t)bottom_y <= (int32_t)point_y)
        return bottom_y & 0xffffff00u;

    return (bottom_y & 0xffffff00u) | 1;
}

/* per-frame update: tracks the owner object's position/state and advances counters */
#define VT(o, off) (((uint32_t *)FIELD(uint32_t, (o), 0))[(off) / 4])

GAME_FN(0x461ab0, THISCALL, void, Panel_Update, (Panel *self)) {
    int32_t x = 0, y = 0;
    uint32_t mouse = self->mouse;
    int32_t old_mouse_x, old_mouse_y;

    CALL_THIS(VT(mouse, 0x04), mouse, &x, &y);
    if ((uint8_t)CALL_THIS(VT(self, PANEL_HIT_TEST), self) &&
        (uint8_t)CALL_THIS(VT(self->mouse, 0x2c), self->mouse)) {
        self->drag_x = self->x - x;
        self->dragging = 1;
        self->drag_y = self->y - y;
    } else if (self->dragging != 0) {
        mouse = self->mouse;
        if ((uint8_t)CALL_THIS(VT(mouse, 0x38), mouse)) {
            self->x = self->drag_x + x;
            self->dragging = 0;
            self->y = self->drag_y + y;
        }
    }

    if (self->progress < 0x80) {
        self->progress += 0xc;
    } else {
        int32_t state = self->state;
        if (state == PANEL_OPENING) {
            self->state = PANEL_OPEN;
            CALL_THIS(VT(self, PANEL_ON_OPENED), self);
        } else if (state == PANEL_SWITCHING || state == PANEL_CLOSING) {
            self->state = PANEL_CLOSED;
            CALL_THIS(VT(self, PANEL_ON_CLOSED), self);
        }
    }

    mouse = self->mouse;
    old_mouse_x = self->last_mouse_x;
    old_mouse_y = self->last_mouse_y;
    self->unknown_c8 = 0;
    self->unknown_d8 = 0;
    CALL_THIS(VT(mouse, 0x04), mouse, &x, &y);
    int32_t idle = self->idle_frames;
    self->last_mouse_x = x;
    mouse = self->mouse;
    self->last_mouse_y = y;
    self->idle_frames = idle + 1;
    if ((uint8_t)CALL_THIS(VT(mouse, 0x2c), mouse)) {
        if (self->idle_frames < 0xc) {
            self->unknown_d8 = 1;
            self->idle_frames = 0xc;
        }
        self->idle_frames = 0;
    }
    if (old_mouse_x != x || old_mouse_y != y) {
        self->idle_frames = 0xc;
    }
}

/* arithmetic shift right */
static int32_t shift_right(int32_t value, unsigned count) {
    count &= 31u;
    if (value < 0)
        return (int32_t)~((~(uint32_t)value) >> count);
    return (int32_t)((uint32_t)value >> count);
}

/* the size, offset and transparency a panel is drawn with while it opens, switches pages or closes */
GAME_FN(0x461c40, THISCALL, void, Panel_GetOpeningRect,
    (Panel *self, int32_t *out_offset, int32_t *out_rect, int32_t *out_size, int32_t *out_alpha)) {
    /* out slots in the original's own frame, the calls below write their results there */
    uint8_t *frame = (uint8_t *)guest_frame();
    int32_t *page_slot = (int32_t *)(frame + 0x10);
    int32_t *width_slot = (int32_t *)(frame + 0x14);
    int32_t *height_slot = (int32_t *)(frame + 0x18);

    if (self->state == PANEL_HIDDEN)
        return;

    *(volatile int32_t *)page_slot = self->page;

    void *ref_object = self->pictures.list.ref.obj;
    VCALL(ref_object, 0, page_slot);

    {
        int32_t page = *(volatile int32_t *)page_slot;
        uint8_t *pictures_base = (uint8_t *)&self->pictures;
        uint32_t *pictures_vtable = (uint32_t *)*(uint32_t *)pictures_base;
        CALL_THIS(pictures_vtable[2], pictures_base, (uint32_t)page, 0xffffffffu);
    }

    {
        uint32_t index = (uint32_t)*(volatile int32_t *)page_slot;
        FIELD(int32_t *, self, 0x38)[index] = 0;       /* the age of the picture's slot */
    }

    {
        uint32_t index = (uint32_t)*(volatile int32_t *)page_slot;
        uint8_t *picture_list = self->pictures.list.images.first;
        uint8_t *picture = (uint8_t *)*(uint32_t *)(picture_list + index * 8u + 4u);
        VCALL(picture, SURFACE_GET_SIZE, width_slot, height_slot);
    }

    int32_t width = *(volatile int32_t *)width_slot;
    int32_t height = *(volatile int32_t *)height_slot;

    out_rect[1] = 0;
    out_rect[0] = 0;
    out_rect[2] = width;
    out_rect[3] = height;

    int32_t state = self->state;
    uint32_t cosine_index;
    if (state == PANEL_OPENING) {
        int32_t progress = self->progress;
        if (progress >= 0x80)
            progress = 0x80;
        cosine_index = ((uint32_t)progress - 0x80u) & 0x1ffu;
    } else if (state == PANEL_SWITCHING) {
        int32_t progress = self->progress;
        uint32_t shifted = (uint32_t)progress + 0x80u;
        int32_t clamped = (int32_t)shifted;
        if (clamped >= 0x100)
            clamped = 0x100;
        cosine_index = ((uint32_t)clamped - 0x80u) & 0x1ffu;
    } else if (state == PANEL_CLOSING) {
        int32_t progress = self->progress;
        if (progress >= 0x80)
            progress = 0x80;
        cosine_index = (0u - (uint32_t)progress) & 0x1ffu;
    } else {
        return;
    }

    int32_t cosine = Math_Cosines[cosine_index];
    int32_t inverse = (int32_t)(0x10000u - (uint32_t)cosine);

    if (state == PANEL_SWITCHING) {
        int32_t wide = (int32_t)((uint32_t)inverse * (uint32_t)width * 2u) / 10;
        out_size[0] = (int32_t)((uint32_t)width - (uint32_t)shift_right(wide, 16));
        int32_t tall = (int32_t)((uint32_t)inverse * (uint32_t)height * 2u) / 10;
        out_size[1] = (int32_t)((uint32_t)height - (uint32_t)shift_right(tall, 16));
        out_alpha[0] = shift_right((int32_t)(0x100u - (uint32_t)inverse), 8);
        out_offset[0] = shift_right(wide, 17);
        out_offset[1] = shift_right(tall, 17);
        return;
    }

    int32_t wide = (int32_t)((uint32_t)inverse * (uint32_t)width * 2u) / 10;
    out_size[0] = (int32_t)((uint32_t)width + (uint32_t)shift_right(wide, 16));
    int32_t tall = (int32_t)((uint32_t)inverse * (uint32_t)height * 2u) / 10;
    out_size[1] = (int32_t)((uint32_t)height + (uint32_t)shift_right(tall, 16));

    int32_t masked = (int32_t)((uint32_t)cosine & 0xffffff00u);
    if (masked < 0xff00)
        cosine = shift_right(cosine, 8);
    else
        cosine = 0xff;

    out_alpha[0] = cosine;
    out_offset[0] = (int32_t)(0u - (uint32_t)shift_right(wide, 17));
    out_offset[1] = (int32_t)(0u - (uint32_t)shift_right(tall, 17));
}

typedef struct Box {
    uint32_t left, top, right, bottom;
} Box;

/* the slots of the original's frame, the last two are its own arguments */
typedef struct DrawWindowStack {
    uint8_t unused_00[0x10];
    uint32_t pos_x;             /* 0x10 */
    uint32_t alpha;             /* 0x14 */
    uint32_t left_end_offset;   /* 0x18 */
    uint32_t offset[2];         /* 0x1c */
    uint32_t size[2];           /* 0x24 */
    Box rect;                   /* 0x2c */
    Box slice_a;                /* 0x3c */
    Box left_end;               /* 0x4c */
    Box slice_c;                /* 0x5c */
    uint32_t unused_6c;
    Surface *target;            /* 0x70 */
    uint32_t pos_y;             /* 0x74 */
} DrawWindowStack;

/* draws the window as it opens, stands or closes. draw_style 1 narrows it in three slices:
 * two ends of 0x3c and the middle between them */
GAME_FN(0x461e40, THISCALL, void, Panel_DrawWindow,
        (Panel *self, Surface *target, Surface *image)) {
    DrawWindowStack *stack = (DrawWindowStack *)guest_frame();
    (void)target;

    VCALL(self, 0x1c, image);
    VCALL(image, SURFACE_SET_KEY_FROM_PIXEL, 0, 0);

    CALL(Panel_GetOpeningRect, self, stack->offset, &stack->rect, stack->size, &stack->alpha);
    CALL(Panel_GetPosition, self, &stack->pos_x, &stack->pos_y);

    if ((uint32_t)self->draw_style == 1) {
        uint32_t state_index = (uint32_t)self->state - 1;
        if (state_index > 4) return;

        if (state_index == PANEL_OPENING - 1) {
            uint32_t left = stack->rect.left;
            uint32_t top = stack->rect.top;
            uint32_t right = stack->rect.right;
            uint32_t bottom = stack->rect.bottom;
            int32_t progress = self->progress;
            uint32_t width_u, product_u;
            int32_t width, product, inset, half_width, half_inset;
            uint32_t center_offset, inset_offset;
            Surface *shown;

            if (progress >= 0x80) progress = 0x80;
            width_u = right - left;
            width = (int32_t)width_u;
            product_u = (width_u - 0x78u) * (uint32_t)progress;
            product = (int32_t)product_u;
            inset = product / 128;
            half_width = width / 2;
            half_inset = inset / 2;
            center_offset = (uint32_t)half_width - (uint32_t)half_inset;
            inset_offset = (uint32_t)half_inset - (uint32_t)half_width;

            stack->slice_a.right = right;
            stack->left_end.left = left;
            stack->left_end.right = left + 0x3cu;
            stack->left_end.top = top;
            stack->slice_a.top = top;
            stack->left_end.bottom = bottom;
            stack->slice_a.bottom = bottom;
            stack->slice_a.left = right - 0x3cu;
            stack->left_end_offset = center_offset;
            stack->slice_c.left = center_offset + left;
            stack->slice_c.top = top;
            stack->slice_c.bottom = bottom;
            stack->slice_c.right = inset_offset + right;

            shown = stack->target;
            VCALL(shown, 0x10, image,
                  center_offset + stack->pos_x, stack->pos_y, stack->alpha,
                  &stack->slice_c, 0, 0);

            VCALL(shown, 0x10, image,
                  stack->left_end_offset + stack->pos_x - 0x3cu, stack->pos_y, stack->alpha,
                  &stack->left_end, 0, 0);

            VCALL(shown, 0x10, image,
                  (uint32_t)half_inset + (uint32_t)half_width + stack->pos_x,
                  stack->pos_y, stack->alpha, &stack->slice_a, 0, 0);
            return;
        }

        if (state_index == PANEL_OPEN - 1) {
            Surface *shown = stack->target;
            VCALL(shown, SURFACE_COPY_KEYED, image,
                  stack->pos_x, stack->pos_y, 0, 0, 0);
            return;
        }

        if (state_index == PANEL_SWITCHING - 1 || state_index == PANEL_CLOSING - 1) {
            uint32_t left = stack->rect.left;
            uint32_t top = stack->rect.top;
            uint32_t right = stack->rect.right;
            uint32_t bottom = stack->rect.bottom;
            int32_t progress = self->progress;
            uint32_t remaining = 0x80u - (uint32_t)progress;
            uint32_t factor = ((int32_t)remaining > 0) ? remaining : 0u;
            uint32_t width_u, product_u;
            int32_t width, product, inset, half_width, half_inset;
            uint32_t center_offset, inset_offset;
            Surface *shown;

            width_u = right - left;
            width = (int32_t)width_u;
            product_u = (width_u - 0x78u) * factor;
            product = (int32_t)product_u;
            inset = product / 128;
            half_width = width / 2;
            half_inset = inset / 2;
            center_offset = (uint32_t)half_width - (uint32_t)half_inset;
            inset_offset = (uint32_t)half_inset - (uint32_t)half_width;

            stack->slice_c.right = right;
            stack->left_end.left = left;
            stack->left_end.right = left + 0x3cu;
            stack->left_end.top = top;
            stack->slice_c.top = top;
            stack->left_end.bottom = bottom;
            stack->slice_c.bottom = bottom;
            stack->slice_c.left = right - 0x3cu;
            stack->left_end_offset = center_offset;
            stack->slice_a.left = center_offset + left;
            stack->slice_a.top = top;
            stack->slice_a.bottom = bottom;
            stack->slice_a.right = inset_offset + right;

            shown = stack->target;
            VCALL(shown, 0x10, image,
                  center_offset + stack->pos_x, stack->pos_y, stack->alpha,
                  &stack->slice_a, 0, 0);

            VCALL(shown, 0x10, image,
                  stack->left_end_offset + stack->pos_x - 0x3cu, stack->pos_y, stack->alpha,
                  &stack->left_end, 0, 0);

            VCALL(shown, 0x10, image,
                  (uint32_t)half_inset + (uint32_t)half_width + stack->pos_x,
                  stack->pos_y, stack->alpha, &stack->slice_c, 0, 0);
            return;
        }
        return;
    }

    {
        uint32_t state_index = (uint32_t)self->state - 1;
        if (state_index > 4) return;

        if (state_index == PANEL_OPEN - 1) {
            Surface *shown = stack->target;
            VCALL(shown, SURFACE_COPY_KEYED, image,
                  stack->pos_x, stack->pos_y, 0, 0, 0);
            return;
        }

        if (state_index == PANEL_OPENING - 1 || state_index == PANEL_SWITCHING - 1 ||
            state_index == PANEL_CLOSING - 1) {
            Surface *shown = stack->target;
            VCALL(shown, 0x10, image,
                  stack->offset[0] + stack->pos_x, stack->offset[1] + stack->pos_y,
                  stack->alpha, &stack->rect,
                  stack->size, 0);
            return;
        }
    }
}

GAME_FN(0x462590, THISCALL, uint32_t, Panel_GetMouse, (Panel *self)) {
    return self->mouse;
}
