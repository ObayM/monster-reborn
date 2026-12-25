/* The on-screen pointer */
#include "../types/image_list.h"
#include "../pictures.h"
#include "../types/screen_object.h"

static void Name_Release(String *s)
{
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

/* tears down the object and its member containers, then calls the base destructor */
GAME_FN(0x40fd10, THISCALL, uint32_t, Pointer_Destruct, (uint8_t *self)) {
    uint32_t key;
    uint32_t upper_out = 0;
    uint32_t lower_out = 0;
    uint32_t erase_out = 0;

    /* the ObjectList part takes itself out of the set of lists */
    FIELD(uint32_t, self, 0) = ADDR(Pointer_Vtable);
    uint8_t *object_list = self + 0xf4;
    FIELD(uint32_t, object_list, 0) = ADDR(ObjectList_Vtable);
    key = (uint32_t)object_list;

    uint32_t *upper_at = (uint32_t *)CALL(DwordMap_FindUpper, &ObjectList_Set, &upper_out, &key);
    uint32_t *lower_at = (uint32_t *)CALL(DwordMap_FindLower, &ObjectList_Set, &lower_out, &key);
    uint32_t lower = *lower_at;
    uint32_t upper = *upper_at;

    uint32_t count = 0;
    CALL(DwordMap_Distance, lower, upper, &count, lower_out);
    CALL(DwordMap_EraseRange, &ObjectList_Set, &erase_out, lower, upper);

    uint32_t objects = object_list != NULL ? (uint32_t)object_list + 4 : 0;
    Vector *list = (Vector *)objects;
    uint32_t end = (uint32_t)list->last;
    uint32_t entry = (uint32_t)list->first;
    while (entry != end) {
        uint32_t vtbl = FIELD(uint32_t, entry, 0);
        CALL_THIS(FIELD(uint32_t, vtbl, 0), entry, 0);
        entry += sizeof(SharedRef);
    }
    CALL(Mem_Free, list->first);
    list->first = NULL;
    list->last = NULL;
    list->end = NULL;

    Layout *pictures = (Layout *)(self + 0x68);
    Name_Release(&pictures->name);
    pictures->list.vtbl = ADDR(ImageList_Vtable);
    CALL_THIS(ImageList_Vtable[5], &pictures->list, 0x7fffffff);
    Vector *images = &pictures->list.images;
    CALL(OwnVec_Erase, images, images->first, images->last);
    CALL_THIS(AT_OwnVec_DestroyRange, images, images->first, images->last);
    CALL(Mem_Free, images->first);
    images->first = NULL;
    images->last = NULL;
    images->end = NULL;
    CALL(AssetList_Destruct, &pictures->list);
    return CALL(SoftCursor_Destruct, self);
}

GAME_DELETE(0x40fed0, Pointer_Delete, Pointer_Destruct)

/* the on screen cursor: which picture it shows, where, and the click effects it spawns */
typedef struct PointerCursor {
    uint32_t vtbl;              /* 0x00 */
    int32_t old_x;              /* 0x04  mouse position of the frame before */
    int32_t old_y;              /* 0x08 */
    uint8_t pad_0c[4];          /* 0x0c */
    uint8_t visible;            /* 0x10 */
    uint8_t pad_11[7];          /* 0x11 */
    uint32_t unknown_18;        /* 0x18  handed to the screen object when the mouse moved */
    uint8_t pad_1c[8];          /* 0x1c */
    uint32_t window;            /* 0x24  HWND that has to be active for the cursor to show */
    int32_t move_x;             /* 0x28  how far the mouse moved this frame */
    int32_t move_y;             /* 0x2c */
    int32_t pos_x;              /* 0x30 */
    int32_t pos_y;              /* 0x34 */
    int32_t origin_y;           /* 0x38  movement plus origin gives the position */
    int32_t origin_x;           /* 0x3c */
    uint8_t pad_40[0x28];       /* 0x40 */
    uint32_t pictures;          /* 0x68  picture list the cursor images come from */
    uint8_t pad_6c[4];          /* 0x6c */
    int32_t *hotspots;          /* 0x70  two ints per cursor, the second is y*1000+x */
    uint8_t pad_74[0x84];       /* 0x74 */
    uint32_t effect_list;       /* 0xf8  the click effects are inserted here */
    uint8_t pad_fc[4];          /* 0xfc */
    uint32_t effect_pos;        /* 0x100 where in the list the next one goes */
    uint8_t pad_104[4];         /* 0x104 */
    uint32_t forced_index;      /* 0x108 when set, always cursor number forced_index + 2 */
    uint8_t pad_10c;            /* 0x10c */
    uint8_t show_click_effect;  /* 0x10d */
} PointerCursor;
_Static_assert(offsetof(PointerCursor, visible) == 0x10, "PointerCursor.visible");
_Static_assert(offsetof(PointerCursor, window) == 0x24, "PointerCursor.window");
_Static_assert(offsetof(PointerCursor, pictures) == 0x68, "PointerCursor.pictures");
_Static_assert(offsetof(PointerCursor, hotspots) == 0x70, "PointerCursor.hotspots");
_Static_assert(offsetof(PointerCursor, effect_list) == 0xf8, "PointerCursor.effect_list");
_Static_assert(offsetof(PointerCursor, effect_pos) == 0x100, "PointerCursor.effect_pos");
_Static_assert(offsetof(PointerCursor, forced_index) == 0x108, "PointerCursor.forced_index");
_Static_assert(offsetof(PointerCursor, show_click_effect) == 0x10d, "PointerCursor.show_click_effect");

/* UI control update: fetch cursor, validate against window/menu, update offsets and notify owner */
GAME_FN(0x47fe90, THISCALL, void, Pointer_Draw, (PointerCursor *self, ScreenObject *screen))
{
    uint8_t *frame = (uint8_t *)guest_frame();
    uint32_t *mouse_x = (uint32_t *)(frame + 0x14);
    uint32_t *mouse_y = (uint32_t *)(frame + 0x10);
    uint8_t *cursor_state = frame + 0x18;
    SharedRef *effect_ref = (SharedRef *)(frame + 0x1c);
    SharedRef picture_ref = {0};

    CALL(ScreenObject_UpdateAll, 4);
    CALL(ScreenObject_DrawAll, screen, 4);

    if (!self->visible)
        return;

    VCALL(Mouse_Object, 0x4, mouse_x, mouse_y);
    *cursor_state = (uint8_t)VCALL(Mouse_Object, 0xc);

    uint32_t index;
    if (self->forced_index != 0)
        index = self->forced_index + 2;
    else
        index = (uint32_t)*cursor_state + 1;

    int32_t hotspot = self->hotspots[index * 2 + 1];
    uint32_t hotspot_y = (uint32_t)(hotspot / 1000);
    uint32_t hotspot_x = (uint32_t)(hotspot % 1000);

    uint32_t picture = CALL(Pointer_GetPicture, &self->pictures, index);
    CALL(SharedRef_ConstructLayer, &picture_ref, picture, 0);
    CALL(SoftCursor_SetPicture, self, picture_ref.vtbl, picture_ref.obj, picture_ref.next,
         picture_ref.prev, hotspot_y, hotspot_x);

    if ((uint8_t)CALL(MouseState_IsLeftClicked, Mouse_Object) != 0) {
        ClickEffect_Pictures = (uint32_t)&self->pictures;
        if (self->show_click_effect) {
            uint32_t allocation = CALL(Mem_Alloc, 0x1c);
            uint32_t effect = 0;
            if (allocation != 0)
                effect = CALL(ClickEffect_Construct, allocation, *mouse_x, *mouse_y);

            effect_ref->obj = NULL;
            effect_ref->vtbl = ADDR(EffectRef_Vtable);
            effect_ref->prev = NULL;
            effect_ref->next = NULL;
            CALL_THIS(EffectRef_Vtable[1], effect_ref);
            if (effect != 0) {
                effect_ref->obj = (void *)(uintptr_t)effect;
                effect_ref->prev = effect_ref;
                effect_ref->next = effect_ref;
            }
            CALL(Vector_InsertEffectRefs, &self->effect_list, self->effect_pos, 1, effect_ref);

            effect_ref->vtbl = ADDR(EffectRef_Vtable);
            SHARED_REF_LEAVE(effect_ref, VCALL(obj, SCREEN_OBJECT_DELETE, 1))
            effect_ref->vtbl = ADDR(BaseRef_Vtable);
        }
    }

    if ((uint8_t)CALL(Window_GetFullscreen) == 0) {
        if ((int32_t)*mouse_y < 0) {
            CALL(SoftCursor_SetHidden, self, 1);
            return;
        }
        if (WIN32(GetActiveWindow) != self->window) {
            CALL(SoftCursor_SetHidden, self, 1);
            return;
        }
    } else {
        uint32_t menu_height = 0;
        uint32_t display = CALL(ThreadTable_GetDisplay);
        if (display != 0)
            menu_height = CALL(Display_GetMenuHeight, display);
        int32_t y = (int32_t)*mouse_y;
        if (y >= 0 && y < (int32_t)menu_height) {
            CALL(SoftCursor_SetHidden, self, 1);
            return;
        }
    }
    CALL(SoftCursor_SetHidden, self, 0);

    int32_t dx = (int32_t)*mouse_x - self->old_x;
    int32_t dy = (int32_t)*mouse_y - self->old_y;
    int32_t cursor_x = self->origin_x + dx;
    int32_t cursor_y = self->origin_y + dy;

    self->pos_x = cursor_x;
    self->move_x = dx;
    self->move_y = dy;
    self->pos_y = cursor_y;

    VCALL(screen, 0x4c, self->unknown_18, dx, dy, 0, 0, 0);
}

/* swaps in a new picture: tells the old one the slot is going away, then clears the table entry and
 * returns the color of the new picture's entry */
GAME_FN(0x480130, THISCALL, uint32_t, Pointer_GetPicture, (uint32_t self, uint32_t arg)) {
    volatile uint32_t *slot = (volatile uint32_t *)((uint8_t *)guest_frame() + 8);
    *slot = arg;

    uint32_t obj = FIELD(uint32_t, self, 0x50);
    CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, obj, 0), 0), obj, (uint32_t)(uintptr_t)slot);

    uint32_t picture = *slot;
    CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, self, 0), 8), self, picture, 0xffffffff);

    uint32_t table = FIELD(uint32_t, self, 0x28);
    uint32_t index = *slot;
    FIELD(uint32_t, table, index * 4) = 0;

    uint32_t base = FIELD(uint32_t, self, 0x60);
    uint32_t color_index = *slot;
    return FIELD(uint32_t, base, color_index * 8 + 4);
}
