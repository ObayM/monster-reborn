/* Widget base and scroll bar */
#include "../types/card_info.h"
#include "../types/duel_list.h"
#include "../pictures.h"

/* remembers where the window the control sits on is */
GAME_FN(0x41c030, THISCALL, void, Control_SetOrigin, (Control *self, int32_t x, int32_t y)) {
    self->origin_x = x;
    self->origin_y = y;
}

/* copies the window position fields into the two outputs */
GAME_FN(0x41c050, THISCALL, uint32_t, Control_GetOrigin, (Control *self, uint32_t *out_x, uint32_t *out_y)) {
    *out_x = self->origin_x;
    *out_y = self->origin_y;
    return self->origin_y;
}

GAME_FN(0x41c070, THISCALL, uint32_t, Control_SetPosition, (Control *self, uint32_t x, uint32_t y)) {
    self->x = x;
    self->y = y;
    return x;
}

GAME_FN(0x41c090, THISCALL, uint32_t, Control_GetPosition, (Control *self, uint32_t *out_x, uint32_t *out_y)) {
    *out_x = self->x;
    *out_y = self->y;
    return self->y;
}

GAME_FN(0x41c0b0, THISCALL, uint32_t, Control_ReturnZero, (Control *self, uint32_t argument)) {
    return 0;
}

/* takes over the mouse shared ref passed by value into this->game, letting go of the old one */
GAME_FN(0x41c0c0, THISCALL, void, Control_SetMouse, (Control *self, uint32_t a, uint32_t b, uint32_t c, uint32_t d)) {
    SharedRef *ref = STACK_ARGS(SharedRef, 0);   /* the shared ref passed by value */
    SharedRef *game = &self->game;
    SharedRef *next;
    void *obj;

    CALL_THIS((*(uint32_t **)self)[0x28 / 4], self);

    if (game != ref) {
        CALL_THIS((*(uint32_t **)game)[1], game);
        next = ref->next;
        if (next != NULL) {
            game->next = ref;
            SharedRef *prev = ref->prev;
            game->prev = prev;
            prev->next = game;
            next = ref->next;
            ref->prev = game;
        }
        obj = ref->obj;
        game->obj = obj;
    } else {
        obj = ref->obj;
        next = ref->next;
    }
    ref->vtbl = ADDR(MouseRef_Vtable);

    if (next == NULL)
        return;
    if (next == ref) {
        if (obj != NULL)
            CALL_THIS((*(uint32_t **)obj)[0x24 / 4], obj, 1);
    } else {
        next->prev = ref->prev;
        ref->prev->next = ref->next;
    }
}

/* makes a shared ref that sits on the game's ring of mouse users */
GAME_FN(0x41c190, THISCALL, uint32_t, Control_GetMouse, (Control *self, SharedRef *out)) {
    SharedRef *game = &self->game;
    out->vtbl = ADDR(MouseRef_Vtable);
    if (game->next != NULL) {
        out->next = game;
        out->prev = game->prev;
        game->prev->next = out;
        game->prev = out;
        out->obj = game->obj;
        return (uint32_t)out;
    }
    out->next = NULL;
    out->prev = NULL;
    out->obj = game->obj;
    return (uint32_t)out;
}

/* common start of the duel scroll bars, before the concrete class sets its own vtable */
GAME_FN(0x41c1e0, THISCALL, uint32_t, ScrollBar_ConstructBase, (uint32_t *self)) {
    ScrollBar *scroll = (ScrollBar *)self;
    uint32_t mouse;

    scroll->control.game.obj = NULL;
    scroll->control.game.vtbl = ADDR(MouseRef_Vtable);
    scroll->control.game.next = NULL;
    scroll->control.game.prev = NULL;
    scroll->control.y = 0;
    scroll->control.x = 0;
    scroll->control.origin_y = 0;
    scroll->control.origin_x = 0;
    scroll->drag_mode = -1;
    scroll->unknown_34 = 0xffffffff;
    scroll->control.vtbl = ADDR(ScrollBar_Vtable);
    scroll->reported_part = 0;
    scroll->shown = 0;
    scroll->height = 0x10;
    scroll->arrow_width = 0x10;
    scroll->knob_width = 0x10;
    scroll->track_width = 0x80;
    FIELD(uint8_t, scroll, 0x50) = 0;
    scroll->minimum = 0;
    scroll->maximum = 0x70;
    scroll->value = 0;
    mouse = CALL(Mouse_Get);
    CALL(Control_SetMouse, self, ADDR(MouseRef_Vtable), mouse, 0, 0);
    return (uint32_t)self;
}

/* destructor: restores the base vtables and lets go of the shared game reference */
GAME_FN(0x41c2a0, THISCALL, void, Control_Destruct, (Control *self)) {
    SharedRef *ref = &self->game;
    self->vtbl = ADDR(Control_Vtable);
    ref->vtbl = ADDR(MouseRef_Vtable);
    if (ref->next) {
        if (ref->next == ref) {
            if (ref->obj) {
                uint32_t *vtable = *(uint32_t **)ref->obj;
                CALL_THIS(vtable[0x24 / 4], ref->obj, 1);
            }
        } else {
            ref->next->prev = ref->prev;
            ref->prev->next = ref->next;
        }
        ref->prev = NULL;
        ref->next = NULL;
    }
    ref->obj = NULL;
    ref->vtbl = ADDR(BaseRef_Vtable);
}

GAME_FN(0x41c320, THISCALL, uint32_t, Control_CallBothHooks, (Control *self, uint32_t arg)) {
    uint32_t first = CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, self, 0), 0x18), self, arg);
    return CALL_THIS(FIELD(uint32_t, FIELD(volatile uint32_t, self, 0), 0x1c), self, arg) | first;
}

GAME_DELETE(0x41c350, Control_Delete, Control_Destruct)

GAME_FN(0x41c370, CDECLCALL, uint32_t, Mouse_Get, (void)) {
    return (uint32_t)(uintptr_t)Mouse_Object;
}

/* the scroll position, or 0 while the bar is hidden */
GAME_FN(0x41c380, THISCALL, uint32_t, ScrollBar_GetValue, (ScrollBar *self)) {
    if (!self->shown) {
        return 0;
    }
    return (uint32_t)self->value;
}

GAME_DELETE(0x41c390, ScrollBar_DeleteCore, ScrollBar_DestructCore)

typedef struct RefOwner RefOwner;

struct RefOwner {
    uint32_t vtbl;      /* 0x00 */
    SharedRef ref;      /* 0x04 */
};
_Static_assert(offsetof(RefOwner, ref) == 4, "RefOwner");

/* the destructor body the scroll bar ends in: resets the vtables and lets go of the embedded reference */
GAME_FN(0x41c3b0, THISCALL, void, ScrollBar_DestructCore, (RefOwner *self)) {
    SharedRef *ref = &self->ref;
    self->vtbl = ADDR(Control_Vtable);
    ref->vtbl = ADDR(MouseRef_Vtable);
    if (ref->next) {
        if (ref->next == ref) {
            if (ref->obj) {
                uint32_t *vtable = *(uint32_t **)ref->obj;
                CALL_THIS(vtable[0x24 / 4], ref->obj, 1);
            }
        } else {
            ref->next->prev = ref->prev;
            ref->prev->next = ref->next;
        }
        ref->prev = NULL;
        ref->next = NULL;
    }
    ref->obj = NULL;
    ref->vtbl = ADDR(BaseRef_Vtable);
}

/* lets go of the reference a control holds to the game: unhook it from the ring, delete the game when this was the last one */
static void Control_ReleaseGame(Control *control) {
    SharedRef *game = &control->game;
    control->vtbl = ADDR(Control_Vtable);
    game->vtbl = ADDR(MouseRef_Vtable);
    if (game->next != NULL) {
        if (game->next == game) {
            void *obj = game->obj;
            if (obj != NULL) {
                VCALL(obj, 0x24, 1);
            }
        } else {
            game->next->prev = game->prev;
            game->prev->next = game->next;
        }
        game->prev = NULL;
        game->next = NULL;
    }
    game->obj = NULL;
    game->vtbl = ADDR(BaseRef_Vtable);
}

/* destructor of the detail panel's scroll bar */
GAME_FN(0x41c450, THISCALL, void, DetailScrollBar_Destruct, (DetailScrollBar *self)) {
    Control_ReleaseGame(&self->control);
}

GAME_DELETE(0x41c6b0, DetailScrollBar_Delete, DetailScrollBar_Destruct)

/* Takes the pictures and sets the track to their height. */
GAME_FN(0x41c920, THISCALL, uint32_t, DetailScrollBar_Attach, (DetailScrollBar *self, Surface *picture)) {
    /* the measuring call is handed pointers into this function's own frame: the slots that held this and the picture */
    uint8_t *frame = (uint8_t *)guest_frame();
    uint32_t *width_slot = (uint32_t *)(frame + 4);
    uint32_t *picture_slot = (uint32_t *)(frame + 0xc);

    *width_slot = (uint32_t)self;
    picture = (Surface *)*picture_slot;
    self->picture = picture;

    VCALL(picture, SURFACE_GET_SIZE, width_slot, picture_slot);

    self->breadth = 0x10;
    self->arrow_length = 0x10;
    self->knob_length = 0x10;
    self->track_length = (int32_t)(*picture_slot - 0x20);
    self->step = 0x13;
    self->horizontal = 0;
    return VCALL(self, CONTROL_SET_ORIGIN, 0xba, 0x16c);
}

/* draws the part `source` of the bar's picture at height `top` */
#define DRAW_PIECE(top) \
    do { \
        Surface *picture = self->picture; \
        int32_t x = self->control.x + self->control.origin_x; \
        int32_t y = top; \
        VCALL(target, SURFACE_DRAW, picture, x, y, source, 0, 0); \
    } while (0)

/* A hidden bar draws only the top of its picture, one arrow high. Otherwise the two arrows and the knob. */
GAME_FN(0x41c980, THISCALL, uint32_t, DetailScrollBar_Draw, (DetailScrollBar *self, Surface *target))
{
    volatile struct rect *source = (volatile struct rect *)((uint8_t *)guest_frame() + 0x0c);

    if (self->shown == 0) {
        Surface *picture = self->picture;

        source->left = picture->clip_left;
        source->top = picture->clip_top;
        source->right = picture->clip_right;
        source->right = self->arrow_length;
        source->bottom = picture->clip_bottom;
        int32_t x = self->control.x + self->control.origin_x;
        int32_t y = self->control.y + self->control.origin_y;
        VCALL(target, SURFACE_DRAW, picture, x, y, source, 0, 0);
        return 0;
    }

    if (self->reported_part == -1) {                /* the top arrow is held down */
        source->left = 0x20;
        source->top = 0;
        source->right = 0x30;
        source->bottom = 0x10;
    } else {
        source->left = 0x10;
        source->top = 0;
        source->right = 0x20;
        source->bottom = 0x10;
    }
    DRAW_PIECE(self->control.y + self->control.origin_y);

    int32_t reported_part = self->reported_part;
    int32_t track_length = self->track_length;
    if (reported_part == 1) {                       /* the bottom arrow is held down */
        source->left = 0x20;
        source->right = 0x30;
    } else {
        source->left = 0x10;
        source->right = 0x20;
    }
    source->top = track_length + 0x10;
    source->bottom = track_length + 0x20;
    DRAW_PIECE(self->arrow_length + track_length + self->control.origin_y + self->control.y);

    int32_t drag_mode = self->drag_mode;
    int32_t knob_offset;

    source->left = 0x10;
    source->top = 0x10;
    source->right = 0x20;
    source->bottom = 0x20;
    if (drag_mode == 3) {                           /* the knob is being dragged */
        knob_offset = self->drag_position;
    } else {
        uint32_t slack = self->track_length - self->knob_length;
        int32_t minimum = self->minimum;
        int32_t maximum = self->maximum;
        uint32_t scaled = slack * (uint32_t)(self->value - minimum);
        int32_t span = maximum - minimum;
        knob_offset = (int32_t)(scaled + (uint32_t)(span / 2)) / span;
    }
    DRAW_PIECE(self->arrow_length + self->control.origin_y + knob_offset + self->control.y);
    return 0;
}

static void release_string(String *s) {
    if (s->text) {
        uint8_t *users = (uint8_t *)s->text - 1;
        uint8_t count = *users;
        if (count == 0 || count == 0xff)
            CALL(Mem_Free, users);
        else
            *users = count - 1;
    }
    String_Reset(s);
}

static void leave_ring(SharedRef *ref) {
    if (ref->next) {
        if (ref->next == ref) {
            if (ref->obj)
                VCALL(ref->obj, 0x24, 1);
        } else {
            ref->next->prev = ref->prev;
            ref->prev->next = ref->next;
        }
        ref->prev = NULL;
        ref->next = NULL;
    }
    ref->obj = NULL;
}

/* drops the pictures and lets go of the mouse */
GAME_FN(0x43a7b0, THISCALL, void, ScrollBar_Destruct, (ScrollBar *self)) {
    Layout *pictures = &self->pictures;
    release_string(&pictures->name);
    pictures->list.vtbl = ADDR(ImageList_Vtable);
    VCALL(&pictures->list, 0x14, 0x7fffffff);
    Vector *images = &pictures->list.images;
    CALL(OwnVec_Erase, images, images->first, images->last);
    CALL(OwnVec_Clear, images);
    CALL(AssetList_Destruct, pictures);

    self->control.vtbl = ADDR(Control_Vtable);
    SharedRef *mouse = &self->control.game;
    mouse->vtbl = ADDR(MouseRef_Vtable);
    leave_ring(mouse);
    mouse->vtbl = ADDR(BaseRef_Vtable);
}

GAME_DELETE(0x43a8d0, ScrollBar_Delete, ScrollBar_Destruct)

/* clears a stack string completely, including the allocator byte's padding */
static void String_Clear(String *s) {
    s->alloc = 0;
    ((uint8_t *)s)[1] = 0;
    ((uint8_t *)s)[2] = 0;
    ((uint8_t *)s)[3] = 0;
    String_Reset(s);
}

static uint32_t Text_Length(const char *text) {
    uint32_t count = 0;
    while (text[count] != 0) count++;
    return count;
}

static void Copy_Chars(char *dst, const char *src, uint32_t count) {
    while (count != 0) {
        *dst++ = *src++;
        count--;
    }
}

/* builds the duel/list path, passes it to the pictures layout, and unpacks the bar's sizes */
GAME_FN(0x43ba30, THISCALL, uint32_t, ScrollBar_LoadLayout,
        (ScrollBar *self, const char *name, uint32_t style)) {
    String path;
    String literal_copy;
    String path_copy;
    uint32_t joined[4] = {0, 0, 0, 0};

    String_Clear(&path);
    String_Clear(&literal_copy);
    String_Clear(&path_copy);

    path.alloc = (uint8_t)(uint32_t)name;
    CALL(String_Tidy, &path, 0);

    const char *prefix = (const char *)STR(0x5eb9f4, "duel/list/");
    uint32_t prefix_len = Text_Length(prefix);
    if ((CALL(String_Reserve, &path, prefix_len, 1) & 0xff) != 0) {
        char *text = path.text;
        Copy_Chars(text, prefix, prefix_len);
        path.length = prefix_len;
        text[prefix_len] = 0;
    }

    uint32_t name_len = Text_Length(name);
    if (String_NoPosition - path.length <= name_len) {
        CALL(String_ThrowLengthError);
    }

    if (name_len != 0) {
        uint32_t new_length = path.length + name_len;
        if ((CALL(String_Reserve, &path, new_length, 0) & 0xff) != 0) {
            char *text = path.text;
            Copy_Chars(text + path.length, name, name_len);
            CALL(String_SetLength, &path, new_length);
        }
    }

    const char *source = path.text;
    if (source == NULL) {
        source = (const char *)ADDR(String_Empty);
    }

    /* MSVC's empty allocator bytes, one slot per temporary string */
    uint32_t path_arg = CALL(String_Construct, &path_copy, source,
                             (uint8_t *)guest_frame() + 0x58);
    uint32_t literal_arg = CALL(String_Construct, &literal_copy,
                                (const char *)STR(0x5eb5e0, "Mege/y/"),
                                (uint8_t *)guest_frame() + 0x13);
    CALL(String_Concat, joined, literal_arg, path_arg);

    VCALL(&self->pictures, 0, joined[0], joined[1], joined[2], joined[3]);

    CALL(String_Tidy, &literal_copy, 1);
    CALL(String_Tidy, &path_copy, 1);

    self->style = style;

    uint32_t size_data = FIELD(uint32_t, self, 0x6c);
    int32_t sizes = FIELD(int32_t, size_data, 4);

    self->unknown_60 = 5;
    FIELD(uint8_t, self, 0x50) = 1;

    self->height = sizes / 10000000;
    self->arrow_width = (sizes / 100000) % 100;
    self->knob_width = (sizes / 1000) % 100;
    self->track_width = sizes % 1000;

    char *text = path.text;
    if (text == NULL) {
        return 0;
    }

    uint8_t *users = (uint8_t *)text - 1;
    uint8_t count = *users;
    if (count == 0 || count == 0xff) {
        return CALL(Mem_Free, users);
    }

    *users = (uint8_t)(count - 1);
    return (uint32_t)text;
}

/* centers the bar's position (control.x / control.y) around a point, using the stored sizes */
GAME_FN(0x43bc40, THISCALL, void, ScrollBar_CenterAt, (ScrollBar *self, int32_t x, int32_t y)) {
    uint32_t half_width = (uint32_t)self->track_width + (uint32_t)self->arrow_width * 2;
    self->control.x = (int32_t)((uint32_t)x - (uint32_t)((int32_t)half_width / 2));
    self->control.y = (int32_t)((uint32_t)y - (uint32_t)(self->height / 2));
}

typedef struct {
    uint8_t unknown_00[0x10];
    int32_t pointer_x;          /* 0x10 */
    int32_t pointer_y;          /* 0x14 */
    SharedRef mouse;            /* 0x18 */
} HitTestFrame;

/* finds which part of the bar the pointer is over: -1 the up arrow, 1 the down arrow, 3 the knob */
GAME_FN(0x43bc70, THISCALL, void, ScrollBar_FindPartAtPointer, (ScrollBar *self)) {
    volatile HitTestFrame *frame = (volatile HitTestFrame *)guest_frame();

    if (self->style == 1) {
        /* ask which object is under the pointer, then that object for the pointer position */
        volatile SharedRef *hit = (volatile SharedRef *)VCALL(self, 0x24, &frame->mouse);
        void *mouse = hit->obj;
        VCALL(mouse, 4, &frame->pointer_x, &frame->pointer_y);

        /* the mouse reference the hit test filled in is taken off its ring again */
        frame->mouse.vtbl = ADDR(MouseRef_Vtable);
        uint32_t next = *(volatile uint32_t *)&frame->mouse.next;
        if (next != 0) {
            if (next == (uint32_t)&frame->mouse) {
                uint32_t obj = (uint32_t)frame->mouse.obj;
                if (obj != 0)
                    VCALL(obj, 0x24, 1);
            } else {
                ((SharedRef *)next)->prev = frame->mouse.prev;
                SharedRef *prev = frame->mouse.prev;
                prev->next = frame->mouse.next;
            }
        }

        int32_t x = frame->pointer_x - (self->control.x + self->control.origin_x);
        int32_t y = frame->pointer_y - (self->control.y + self->control.origin_y);
        self->pointed_part = 0;

        if (y >= 0 && y < self->height && x >= 0) {
            int32_t arrow = self->arrow_width;
            int32_t track = self->track_width;
            if (x < track + arrow * 2) {
                if (x < arrow)
                    self->pointed_part = -1;
                else if (x >= track + arrow)
                    self->pointed_part = 1;
            }
        }

        if (y >= 0x35 && y < 0x55) {
            int32_t knob;
            if (self->drag_mode == 3) {
                knob = self->drag_position;
            } else {
                int32_t span = self->maximum - self->minimum;
                int32_t travel = self->track_width - self->knob_width;
                knob = (travel * (self->value - self->minimum) + span / 2) / span;
            }
            int32_t arrow = self->arrow_width;
            if (x >= arrow + knob && x < self->knob_width + arrow + knob) {
                self->pointed_part = 3;
                self->drag_position = knob;
            }
        }
    } else {
        CALL(ScrollBar_SetHitRegion, self);
    }
}

/* where the knob sits on a track of this width: the dragged spot, or the value scaled and rounded */
static int32_t ScrollBar_KnobPosition(ScrollBar *self, int32_t width)
{
    if (self->drag_mode == 3) {
        return self->drag_position;
    }
    int32_t range = self->maximum - self->minimum;
    return (range / 2 + (self->value - self->minimum) * width) / range;
}

/* the picture's offset, x * 1000 + y */
static int32_t ScrollBar_PictureOffset(ScrollBar *self, uint32_t index)
{
    return FIELD(int32_t, self->pictures.list.names, index * 8 + 4);
}

/* index is read again after each call, those calls may change it */
static void *ScrollBar_Picture(ScrollBar *self, uint32_t *index)
{
    void *shared = self->pictures.list.ref.obj;
    VCALL(shared, 0x00, index);
    VCALL(&self->pictures, 0x08, *index, 0xffffffff);
    FIELD(uint32_t *, self, 0x8c)[*index] = 0;
    return ((OwnedPtr *)self->pictures.list.images.first)[*index].ptr;
}

/* draws a slider: the bar, its knob (a turning one in style 1) and the two arrow buttons */
GAME_FN(0x43bde0, THISCALL, uint32_t, ScrollBar_Draw, (ScrollBar *self, uint32_t target))
{
    if (!self->shown) {
        return 0;
    }

    uint32_t left = self->control.x + self->control.origin_x;
    uint32_t top = self->control.y + self->control.origin_y;

    int32_t width, height;
    uint32_t bar = CALL(ImageList_Get, &self->pictures, 0);
    VCALL(bar, SURFACE_GET_SIZE, &width, &height);
    bar = CALL(ImageList_Get, &self->pictures, 0);
    VCALL(target, 0x4c, bar, self->control.origin_x - width / 2, top, 0, 0, 0);

    uint32_t style = self->style;
    if (style == 1) {
        int32_t knob_width, knob_height;
        uint32_t knob = CALL(ImageList_Get, &self->pictures, 1);
        VCALL(knob, SURFACE_GET_SIZE, &knob_width, &knob_height);

        int32_t track = self->track_width - self->knob_width;
        int32_t half = track / 2;
        int32_t from_middle = ScrollBar_KnobPosition(self, track) - half;
        int32_t turn = (from_middle << 7) / half;
        int32_t bob = (Math_Cosines[turn & 0x1ff] << 3) >> 16;
        int32_t position = ScrollBar_KnobPosition(self, track);

        knob = CALL(ImageList_Get, &self->pictures, 1);
        uint32_t x = self->knob_width / 2 + position + left + self->arrow_width;
        CALL(Sprite_DrawRotScaled, target, knob, x, bob + top + 0x3d, from_middle / -14, 0x10000, 0x10000, 0);
    } else {
        uint32_t clip[4];
        clip[0] = 0;
        clip[1] = 0;
        clip[2] = self->track_width + left + self->arrow_width;
        clip[3] = 600;
        uint32_t *rect = style == 6 ? clip : NULL;

        int32_t offset = ScrollBar_PictureOffset(self, 1);
        int32_t position = ScrollBar_KnobPosition(self, self->track_width - self->knob_width);
        uint32_t index = 1;
        void *knob = ScrollBar_Picture(self, &index);

        uint32_t x = position - offset / 1000 + left + self->arrow_width;
        VCALL(target, 0x4c, knob, x, top - offset % 1000, 0, 0, rect);
    }

    /* the left arrow, lit while hovered or held */
    uint32_t index = ((self->reported_part == -1) + (self->pointed_part == -1)) * 2 + 2;
    int32_t offset = ScrollBar_PictureOffset(self, index);
    void *arrow = ScrollBar_Picture(self, &index);
    VCALL(target, 0x4c, arrow, left - offset / 1000, top - offset % 1000, 0, 0, 0);

    index = ((self->reported_part == 1) + (self->pointed_part == 1)) * 2 + 3;
    offset = ScrollBar_PictureOffset(self, index);
    arrow = ScrollBar_Picture(self, &index);
    uint32_t x = left - offset / 1000 + self->track_width + self->arrow_width;
    VCALL(target, 0x4c, arrow, x, top - offset % 1000, 0, 0, 0);

    return 0;
}

/* constructs a scroll bar: its control base, measurements, mouse reference and picture layout */
GAME_FN(0x4482d0, THISCALL, uint32_t, ScrollBar_Construct, (ScrollBar *self)) {
    uint32_t mouse[4];
    uint32_t mouse_obj;
    uint8_t alloc;
    Layout *pictures;

    self->control.game.obj = NULL;
    self->control.game.vtbl = ADDR(MouseRef_Vtable);
    self->control.game.prev = NULL;
    self->control.game.next = NULL;
    self->control.y = 0;
    self->control.x = 0;
    self->control.origin_y = 0;
    self->control.origin_x = 0;
    self->drag_mode = -1;
    self->unknown_34 = 0xffffffff;
    self->control.vtbl = ADDR(ScrollBar_Vtable);
    self->reported_part = 0;
    self->shown = 0;
    self->height = 16;
    self->arrow_width = 16;
    self->knob_width = 16;
    self->track_width = 128;
    FIELD(uint8_t, self, 0x50) = 0;
    self->minimum = 0;
    self->maximum = 112;
    self->value = 0;

    mouse_obj = CALL(Mouse_Get);
    mouse[0] = ADDR(MouseRef_Vtable);
    mouse[1] = mouse_obj;
    mouse[2] = 0;
    mouse[3] = 0;
    CALL(Control_SetMouse, self, mouse[0], mouse[1], mouse[2], mouse[3]);

    pictures = &self->pictures;
    CALL(AssetList_Construct, pictures);

    alloc = ORIG_STACK(uint8_t, 0x0f);
    pictures->list.images.first = NULL;
    pictures->list.images.alloc = alloc;
    pictures->list.images.last = NULL;
    pictures->list.images.end = NULL;
    pictures->list.vtbl = ADDR(ImageList_Vtable);
    pictures->list.has_load_options = 0;
    pictures->list.load_option_c = 0;
    pictures->list.load_option_b = 0;
    pictures->list.load_option_a = 0;

    alloc = ORIG_STACK(uint8_t, 0x0f);
    pictures->name.alloc = alloc;
    CALL(String_Tidy, &pictures->name, 0);

    pictures->list.vtbl = ADDR(Layout_Vtable);
    self->control.vtbl = ADDR(InputRef_Vtable) + 0x8;
    return (uint32_t)self;
}

/* ScrollBar destructor: frees the layout's name, tears down the picture list, clears the image
 * array, restores the base vtables and unlinks the shared mouse reference */
GAME_FN(0x448870, THISCALL, void, ScrollBar_DestructBase, (ScrollBar *self)) {
    char *text = self->pictures.name.text;
    if (text != NULL) {
        uint8_t *users = (uint8_t *)text - 1;
        uint8_t count = *users;
        if (count == 0 || count == 0xff) {
            CALL(Mem_Free, users);
        } else {
            *users = (uint8_t)(count - 1);
        }
    }
    self->pictures.name.text = NULL;
    self->pictures.name.length = 0;
    self->pictures.name.room = 0;

    ImageList *list = &self->pictures.list;
    list->vtbl = ADDR(ImageList_Vtable);
    CALL_THIS(GAME_VAR(uint32_t, ADDR(ImageList_Vtable) + 0x14), list, 0x7fffffff);

    Vector *images = &list->images;
    uint8_t *last = images->last;
    uint8_t *first = images->first;
    CALL(OwnVec_Erase, images, first, last);
    CALL(OwnVec_Clear, images);
    CALL(AssetList_Destruct, list);

    self->control.vtbl = ADDR(Control_Vtable);
    self->control.game.vtbl = ADDR(MouseRef_Vtable);

    SharedRef *shared = &self->control.game;
    if (shared->next != NULL) {
        if (shared->next == shared) {
            /* the last reference: let the object delete itself */
            if (shared->obj != NULL) {
                uint32_t *vtable = *(uint32_t **)shared->obj;
                CALL_THIS(vtable[9], shared->obj, 1);
            }
        } else {
            shared->next->prev = shared->prev;
            shared->prev->next = shared->next;
        }
        shared->prev = NULL;
        shared->next = NULL;
    }
    shared->obj = NULL;
    shared->vtbl = ADDR(BaseRef_Vtable);
}

GAME_DELETE(0x448990, ScrollBar_DeleteBase, ScrollBar_DestructBase)

/* the part of the scroll bar the pointer is on, as pointed_part: -1 and 1 the arrows, -2 and 2 around the knob, 3 the knob */
typedef struct HitLocal {
    int32_t x;          /* 0x00 */
    int32_t y;          /* 0x04 */
    uint32_t node[4];   /* 0x08  a temporary MouseRef ring node: {vtbl, object, next, prev} */
} HitLocal;

GAME_FN(0x4867f0, THISCALL, void, ScrollBar_SetHitRegion, (ScrollBar *self)) {
    HitLocal loc = {0};
    uint32_t result = VCALL(self, 0x24, loc.node);
    uint32_t object = FIELD(uint32_t, result, 4);
    VCALL(object, 4, &loc.x, &loc.y);

    loc.node[0] = ADDR(MouseRef_Vtable);
    if (loc.node[2] != 0) {
        if (loc.node[2] == (uint32_t)(uintptr_t)&loc.node[0]) {
            if (loc.node[1] != 0) {
                VCALL(loc.node[1], 0x24, 1);
            }
        } else {
            /* unlink the temporary node from the ring again */
            FIELD(uint32_t, loc.node[2], 0xc) = loc.node[3];
            FIELD(uint32_t, loc.node[3], 0x8) = loc.node[2];
        }
    }

    int32_t a = loc.x - (self->control.x + self->control.origin_x);
    int32_t b = loc.y - (self->control.y + self->control.origin_y);
    if (FIELD(uint8_t, self, 0x50) != 0) {
        int32_t t = a;
        a = b;
        b = t;
    }

    self->pointed_part = 0;
    if (a < 0 || a >= self->height || b < 0) {
        return;
    }

    int32_t arrow_width = self->arrow_width;
    int32_t track_width = self->track_width;
    if (b >= track_width + arrow_width * 2) {
        return;
    }

    int32_t knob;
    if (self->drag_mode == 3) {
        knob = self->drag_position;
    } else {
        int32_t span = self->maximum - self->minimum;
        knob = ((track_width - self->knob_width) * (self->value - self->minimum) + span / 2) / span;
    }

    if (b < arrow_width) {
        self->pointed_part = -1;
        return;
    }
    if (b >= track_width + arrow_width) {
        self->pointed_part = 1;
        return;
    }
    if (b < arrow_width + knob) {
        self->pointed_part = -2;
        return;
    }
    if (b >= self->knob_width + arrow_width + knob) {
        self->pointed_part = 2;
        return;
    }
    self->pointed_part = 3;
    self->drag_position = knob;
}

/* one frame of scroll bar state: dragging the knob, and repeating while an arrow is held */
GAME_FN(0x4869a0, THISCALL, uint32_t, ScrollBar_Update, (ScrollBar *scroll)) {
    uint32_t mouse_ref[4];
    uint32_t press_ref[4];
    int32_t mouse_y, mouse_x;
    uint32_t owner, game;
    uint8_t pointed;

    if (scroll->shown == 0) {
        return 0;
    }

    owner = CALL_THIS(((uint32_t *)scroll->control.vtbl)[0x24 / 4], scroll, mouse_ref);
    game = FIELD(uint32_t, owner, 4);
    CALL_THIS(((uint32_t *)*(uint32_t *)game)[0x04 / 4], game, &mouse_x, &mouse_y);
    mouse_ref[0] = ADDR(MouseRef_Vtable);
    CALL(SharedRef_Unlink, mouse_ref);

    mouse_x = mouse_x - (scroll->control.x + scroll->control.origin_x);
    mouse_y = mouse_y - (scroll->control.y + scroll->control.origin_y);
    if ((uint8_t)scroll->unknown_50 != 0) {
        int32_t across = mouse_x;
        mouse_x = mouse_y;
        mouse_y = across;
    }

    VCALL(scroll, CONTROL_UPDATE);
    scroll->reported_part = 0;
    owner = CALL_THIS(((uint32_t *)scroll->control.vtbl)[0x24 / 4], scroll, mouse_ref);
    game = FIELD(uint32_t, owner, 4);
    pointed = (uint8_t)CALL_THIS(((uint32_t *)*(uint32_t *)game)[0x0c / 4], game);
    mouse_ref[0] = ADDR(MouseRef_Vtable);
    CALL(SharedRef_Unlink, mouse_ref);

    if (pointed == 0) {
        scroll->drag_mode = 0;
        scroll->drag_position = 0;
        scroll->unknown_34 = -1;
        return 0;
    }

    if (scroll->drag_mode == 3) {
        int32_t position, room;
        scroll->pointed_part = 3;
        position = mouse_y - (scroll->arrow_width + scroll->unknown_34);
        if (position <= 0) {
            scroll->drag_position = 0;
            scroll->value = scroll->minimum;
            return 0;
        }
        room = scroll->track_width - scroll->knob_width;
        if (position >= room) {
            scroll->drag_position = room;
            scroll->value = scroll->maximum;
            return 0;
        }
        {
            int32_t low = scroll->minimum;
            int32_t span = scroll->maximum - low;
            scroll->drag_position = position;
            span = span * position;
            scroll->value = (room / 2 + span) / room + low;
        }
        return 0;
    }

    if (scroll->pointed_part != 0) {
        owner = CALL_THIS(((uint32_t *)scroll->control.vtbl)[0x24 / 4], scroll, mouse_ref);
        game = FIELD(uint32_t, owner, 4);
        pointed = (uint8_t)CALL_THIS(((uint32_t *)*(uint32_t *)game)[0x2c / 4], game);
        mouse_ref[0] = ADDR(MouseRef_Vtable);
        CALL(SharedRef_Unlink, mouse_ref);
        if (pointed != 0) {
            owner = CALL_THIS(((uint32_t *)scroll->control.vtbl)[0x24 / 4], scroll, press_ref);
            game = FIELD(uint32_t, owner, 4);
            CALL_THIS(((uint32_t *)*(uint32_t *)game)[0x18 / 4], game);
            press_ref[0] = ADDR(MouseRef_Vtable);
            CALL(SharedRef_Unlink, press_ref);
            scroll->unknown_38 = 0;
            scroll->drag_mode = scroll->pointed_part;
            if (scroll->pointed_part == 3) {
                scroll->unknown_34 = mouse_y - scroll->arrow_width - scroll->drag_position;
            }
        }
    }

    {
        int32_t part = scroll->pointed_part;
        int32_t count;
        if (scroll->drag_mode != part) {
            return 0;
        }
        count = scroll->unknown_38;
        if ((count & 0xf) == 0) {
            int32_t moved;
            switch (part) {
            case 1:
                if (scroll->shown) {
                    scroll->value += (scroll->value < scroll->maximum) ? 1 : 0;
                }
                break;
            case -1:
                if (scroll->shown) {
                    scroll->value -= (scroll->value > scroll->minimum) ? 1 : 0;
                }
                break;
            case 2:
                if (scroll->shown) {
                    moved = scroll->unknown_60 + scroll->value;
                    if (!(moved < scroll->maximum)) moved = scroll->maximum;
                    scroll->value = moved;
                }
                break;
            case -2:
                if (scroll->shown) {
                    moved = scroll->value - scroll->unknown_60;
                    if (!(moved > scroll->minimum)) moved = scroll->minimum;
                    scroll->value = moved;
                }
                break;
            }
        }
        scroll->reported_part = part;
        scroll->unknown_38 = count + (count < 0x10 ? 1 : 0);
    }
    return 0;
}

GAME_EMPTY_INIT(0x486c70, ScrollBar_StaticInit)
