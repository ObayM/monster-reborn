/* Clickable picture button */
#include "../types/asset_list.h"
#include "../types/button.h"
#include "../types/keys.h"
#include "../pictures.h"
#include "../types/surface.h"

/* constructor: two bases, then the vtables and its own fields */
GAME_FN(0x447960, THISCALL, Button *, Button_Construct, (Button *self)) {
    Layout *pictures = &self->pictures;
    CALL(ScreenObject_Construct, self, 1);
    CALL(AssetList_Construct, pictures);
    pictures->list.images.alloc = 0;
    pictures->list.images.first = NULL;
    pictures->list.images.last = NULL;
    pictures->list.images.end = NULL;
    pictures->list.has_load_options = 0;
    pictures->list.load_option_c = 0;
    pictures->list.load_option_b = 0;
    pictures->list.load_option_a = 0;
    pictures->name.alloc = 0;
    pictures->name.text = NULL;
    pictures->name.length = 0;
    pictures->name.room = 0;
    pictures->list.vtbl = ADDR(Layout_Vtable);
    self->input.obj = NULL;
    self->input.vtbl = ADDR(InputRef_Vtable);
    self->input.prev = NULL;
    self->input.next = NULL;
    self->offset_x = 0;
    self->offset_y = 0;
    self->draw_mode = 0;
    self->vtbl = ADDR(Button_Vtable);
    self->by_left = 1;
    self->by_right = 0;
    self->pointed_at = 0;
    self->is_default = 0;
    self->released = 0;
    self->down = 0;
    self->enabled = 1;
    self->clicked = 0;
    return self;
}

/* stores the button's position */
GAME_FN(0x447a50, THISCALL, uint32_t, Button_SetPos, (Button *self, int32_t x, int32_t y)) {
    self->x = x;
    self->y = y;
    return x;
}

/* reads the button's position through two output parameters */
GAME_FN(0x447a70, THISCALL, void, Button_GetPos, (Button *self, int32_t *out_x, int32_t *out_y)) {
    *out_x = self->x;
    *out_y = self->y;
}

/* stores the button's drawing offset */
GAME_FN(0x447a90, THISCALL, uint32_t, Button_SetOffset, (Button *self, int32_t offset_x, int32_t offset_y)) {
    self->offset_x = offset_x;
    self->offset_y = offset_y;
    return offset_x;
}

/* reads both offsets before storing either of them, and returns the y offset */
GAME_FN(0x447ab0, THISCALL, uint32_t, Button_GetOffset, (Button *self, int32_t *out_x, int32_t *out_y)) {
    int32_t offset_x = self->offset_x;
    int32_t offset_y = self->offset_y;
    *out_x = offset_x;
    *out_y = offset_y;
    return offset_y;
}

/* moves the shared reference passed by value (the four arguments) into the button's input, then destroys it */
GAME_FN(0x447ad0, THISCALL, void, Button_SetInput,
        (Button *self, uint32_t arg1, uint32_t arg2, uint32_t arg3, uint32_t arg4))
{
    SharedRef *ref = STACK_ARGS(SharedRef, 0);
    SharedRef *input = &self->input;
    SharedRef *next;
    void *obj;

    VCALL(self, 0x28);

    if (input != ref) {
        VCALL(input, 0x04);
        next = ref->next;
        if (next) {
            input->next = ref;
            SharedRef *prev = ref->prev;
            input->prev = prev;
            prev->next = input;
            next = ref->next;
            ref->prev = input;
        }
        obj = ref->obj;
        input->obj = obj;
    } else {
        obj = ref->obj;
        next = ref->next;
    }

    ref->vtbl = ADDR(InputRef_Vtable);
    if (!next) {
        return;
    }
    if (next == ref) {
        if (obj) {
            VCALL(obj, 0x24, 1);
        }
        return;
    }
    next->prev = ref->prev;
    ref->prev->next = ref->next;
}

/* fills in a reference node and links it at the end of the input ring, or starts an empty one */
GAME_FN(0x447ba0, THISCALL, uint8_t *, Button_GetInput, (Button *self, SharedRef *node)) {
    SharedRef *input = &self->input;

    node->vtbl = ADDR(InputRef_Vtable);

    if (input->next) {
        node->next = input;
        node->prev = input->prev;
        input->prev->next = node;
        input->prev = node;
    } else {
        node->next = NULL;
        node->prev = NULL;
    }
    node->obj = input->obj;

    return (uint8_t *)node;
}

/* follows the mouse to update the button's down, released and clicked state */
GAME_FN(0x447bf0, THISCALL, void, Button_Update, (Button *self))
{
    struct {
        uint32_t unused;
        uint8_t pressed_left;
        uint8_t pressed_right;
        uint8_t released_left;
        uint8_t released_right;
        int32_t y;
        int32_t x;
    } *mouse = (void *)guest_frame();

    if (!self->enabled)
        return;

    VCALL(self->input.obj, 4, &mouse->x, &mouse->y);
    int32_t y = mouse->y;
    int32_t x = mouse->x;

    uint32_t on_picture = 0;
    if ((uint8_t)CALL(Button_HitTest, self, x, y)) {
        uint32_t image = CALL(ImageList_Get, &self->pictures.list, 0);
        VCALL(image, SURFACE_HAS_ALPHA);
        y -= self->y;
        x -= self->x;
        on_picture = VCALL(image, SURFACE_GET_PIXEL_OPACITY, x, y) != 0;
    }

    VCALL(self->input.obj, 0x14, &mouse->pressed_left, &mouse->pressed_right);
    VCALL(self->input.obj, 0x30, &mouse->released_left, &mouse->released_right);

    self->clicking = 0;

    uint32_t left = self->by_left;
    uint32_t right = self->by_right;
    uint32_t pressed = (mouse->pressed_left & left) != 0 || (mouse->pressed_right & right) != 0;
    uint32_t released = (mouse->released_left & left) != 0 || (mouse->released_right & right) != 0;
    self->released = released;

    if (pressed && on_picture) {
        self->down = 1;
        VCALL(self->input.obj, 0x18);
    }
    if (on_picture) {
        /* a press that is still held keeps the button down */
        if (!(self->released && self->down) && !(uint8_t)CALL(Keys_IsPressed, Keys_Object, KEY_CONFIRM))
            goto done;
        self->clicking = 1;
    }
    self->down = 0;
done:
    self->clicked = self->clicking != 0;
}

/* asks the picture list's shared object for the selected item, then sets pointed_at when (x, y) falls in the item's rectangle */
GAME_FN(0x447d80, THISCALL, uint32_t, Button_HitTest, (Button *self, int32_t x, int32_t y))
{
    uint8_t *frame = (uint8_t *)guest_frame();
    uint32_t *item = (uint32_t *)(frame + 0x8);
    uint32_t *width = (uint32_t *)(frame + 0xc);
    uint32_t *height = (uint32_t *)(frame + 0x10);
    Layout *pictures = &self->pictures;

    *item = 0;
    void *provider = pictures->list.ref.obj;
    VCALL(provider, 0, item);
    VCALL(pictures, 8, *item, -1);
    FIELD(uint32_t *, &pictures->list, 0x28)[*item] = 0;
    OwnedPtr *entry = &((OwnedPtr *)pictures->list.images.first)[*item];
    PICTURE_SIZE((uint32_t)entry->ptr, width, height);

    int32_t edge = self->x;
    if (x > edge) {
        edge += *width;
        if (x < edge) {
            edge = self->y;
            if (y > edge) {
                edge += *height;
                if (y < edge) {
                    self->pointed_at = 1;
                    return ((uint32_t)edge & 0xffffff00u) | 1u;
                }
            }
        }
    }
    self->pointed_at = 0;
    return (uint32_t)edge & 0xffffff00u;
}

/* draws the button's picture for the state it is in, onto dst */
GAME_FN(0x447e30, THISCALL, void, Button_Draw, (Button *self, uint8_t *dst))
{
    if (!self->enabled)
        return;

    uint32_t picture;
    uint32_t slot_draw;
    if (self->pointed_at) {
        if (self->draw_mode == 0) {
            picture = self->down;
            slot_draw = SURFACE_COPY_KEYED;
        } else if (self->draw_mode == 1) {
            picture = self->down;
            slot_draw = SURFACE_DRAW;
        } else {
            return;
        }
    } else {
        if (!self->is_default)
            return;
        if (self->draw_mode == 0) {
            picture = 2;
            slot_draw = SURFACE_COPY_KEYED;
        } else if (self->draw_mode == 1) {
            picture = 2;
            slot_draw = SURFACE_DRAW;
        } else {
            return;
        }
    }

    ImageList *list = &self->pictures.list;
    void *picker = list->ref.obj;
    uint32_t *picker_vtbl = *(uint32_t **)picker;
    uint32_t *index = (uint32_t *)(guest_frame() + 0xc);
    *index = picture;
    CALL_THIS(picker_vtbl[0], picker, index);
    picture = *index;

    VCALL(list, 8, picture, -1);
    FIELD(uint32_t *, list, 0x28)[picture] = 0;

    int32_t x = self->x + self->offset_x;
    int32_t y = self->y + self->offset_y;
    VCALL(dst, slot_draw, ((OwnedPtr *)list->images.first)[picture].ptr, x, y, 0, 0, 0);
}

/* scalar deleting destructor: runs the destructor, then frees the object when the low flag bit is set */
GAME_FN(0x448060, THISCALL, uint32_t, Button_Delete, (uint32_t self, uint8_t flags)) {
    CALL(Button_Destruct, self);
    if (flags & 1)
        CALL(Mem_Free, self);
    return self;
}

static void Name_Free(String *name)
{
    char *text = name->text;
    if (text) {
        uint8_t users = text[-1];
        if (users == 0 || users == 0xff)
            CALL(Mem_Free, text - 1);
        else
            text[-1] = (uint8_t)(users - 1);
    }
    String_Reset(name);
}

static void Images_Destroy(Vector *images)
{
    uint8_t *first = images->first;
    CALL_THIS(AT_OwnVec_DestroyRange, images, first, images->last);
    images->last = first;
    for (OwnedPtr *picture = (OwnedPtr *)images->first; picture != (OwnedPtr *)first; picture++)
        CALL(OwnedPtr_Delete, picture, 0);
    CALL(Mem_Free, images->first);
    images->first = NULL;
    images->last = NULL;
    images->end = NULL;
}

static void Layout_Destruct(Layout *layout)
{
    Name_Free(&layout->name);
    layout->list.vtbl = ADDR(ImageList_Vtable);
    CALL_THIS(ImageList_Vtable[5], layout, 0x7fffffff);
    Images_Destroy(&layout->list.images);
    CALL(AssetList_Destruct, layout);
}

GAME_FN(0x448080, THISCALL, uint32_t, Button_Destruct, (Button *self)) {
    SharedRef *mouse = &self->input;
    mouse->vtbl = ADDR(InputRef_Vtable);
    SHARED_REF_LEAVE(mouse, VCALL(obj, 0x24, 1))
    mouse->vtbl = ADDR(BaseRef_Vtable);

    Layout_Destruct(&self->pictures);
    return CALL(ScreenObject_Destruct, self);
}

/* Loads the button's pictures from the layout "Mege/y/" + name, takes its position from the first entry
 * of the list and passes the input reference on to it. */
GAME_FN(0x462430, THISCALL, void, Button_Load,
    (Button *self, const char *name, uint32_t input_vtbl, uint32_t input_obj, uint32_t input_next,
     uint32_t input_prev)) {
    /* input_vtbl to input_prev are a SharedRef passed by value */
    volatile SharedRef *input = STACK_ARGS(SharedRef, 1);
    uint32_t name_string[4], folder[4], path[4];
    volatile uint32_t ref[4];
    uint8_t alloc;

    uint32_t file = CALL(String_Construct, name_string, name, &name);
    uint32_t directory = CALL(String_Construct, folder, STR(0x5eb5e0, "Mege/y/"), &alloc);
    CALL(String_Concat, path, directory, file);
    {
        Layout *pictures = &self->pictures;
        VCALL(pictures, ASSETLIST_LOAD_FROM_FILE, path[0], path[1], path[2], path[3]);
    }
    CALL(String_Tidy, folder, 1);
    CALL(String_Tidy, name_string, 1);

    self->x = (*(AssetEntry *volatile *)&self->pictures.list.names)->priority / 1000;
    self->y = (*(AssetEntry *volatile *)&self->pictures.list.names)->priority % 1000;

    /* join the input reference's ring of users with our own copy */
    ref[0] = ADDR(InputRef_Vtable);
    if (input->next) {
        ref[2] = (uint32_t)input;
        ref[3] = (uint32_t)input->prev;
        input->prev->next = (SharedRef *)ref;
        input->prev = (SharedRef *)ref;
    } else {
        ref[2] = 0;
        ref[3] = 0;
    }
    ref[1] = (uint32_t)input->obj;
    {
        uint32_t slot = BUTTON_SET_INPUT;
        VCALL(self, slot, ref[0], ref[1], ref[2], ref[3]);
    }

    /* the destructor of the reference that came in */
    input->vtbl = ADDR(InputRef_Vtable);
    uint32_t next = FIELD(volatile uint32_t, input, 0x08);
    if (next) {
        if (next == (uint32_t)input) {
            void *mouse = input->obj;
            if (mouse)
                VCALL(mouse, 0x24, 1);
        } else {
            ((SharedRef *)next)->prev = input->prev;
            SharedRef *prev = input->prev;
            prev->next = input->next;
        }
    }
}
