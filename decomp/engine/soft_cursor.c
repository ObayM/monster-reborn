/* Picture that follows the mouse */
#include "../types/std.h"

GAME_DELETE(0x54b370, SoftCursor_Delete, SoftCursor_Destruct)

/* assigns the picture's shared ref (passed by value on the stack) to the cursor and repositions it */
GAME_FN(0x54b390, THISCALL, void, SoftCursor_SetPicture, (uint8_t *self, uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t x, uint32_t y)) {
    SharedRef *ref = STACK_ARGS(SharedRef, 0);
    SharedRef *held;

    FIELD(uint8_t, self, 0x10) = 0;
    FIELD(uint8_t, self, 0x11) = 1;
    CALL(SoftCursor_SetActive, self, 1);

    held = (SharedRef *)(self + 0x14);
    if (held != ref) {
        VCALL(held, 4);
        if (ref->next != NULL) {
            held->next = ref;
            held->prev = ref->prev;
            ref->prev->next = held;
            ref->prev = held;
        }
        held->obj = ref->obj;
    }
    FIELD(uint32_t, self, 4) = x;
    FIELD(uint32_t, self, 8) = y;

    void *surface = FIELD(void *, self, 0x18);
    VCALL(surface, 0x38, self + 0x3c, self + 0x38);

    /* let go of the temporary that carried the ref in */
    ref->vtbl = ADDR(LayerRef_Vtable);
    if (ref->next != NULL) {
        if (ref->next == ref) {
            if (ref->obj != NULL)
                VCALL(ref->obj, 0, 1);
            return;
        }
        ref->next->prev = ref->prev;
        ref->prev->next = ref->next;
    }
}

/* the SoftCursor object: OverHook base first, the cursor's own fields from 0x10 on */
typedef struct SoftCursorFields {
    uint32_t vtable;            /* 0x00 */
    uint32_t unknown_04;        /* 0x04 */
    uint32_t unknown_08;        /* 0x08 */
    uint32_t unknown_0c;        /* 0x0c */
    uint8_t unknown_10;         /* 0x10 */
    uint8_t unknown_11;         /* 0x11 */
    uint8_t unknown_12[2];      /* 0x12 */
    uint32_t layer_vtable;      /* 0x14 */
    uint32_t unknown_18;        /* 0x18 */
    uint32_t unknown_1c;        /* 0x1c */
    uint32_t unknown_20;        /* 0x20 */
    uint32_t hwnd;              /* 0x24  the current window's handle */
    uint32_t unknown_28;        /* 0x28 */
    uint32_t unknown_2c;        /* 0x2c */
    uint32_t unknown_30;        /* 0x30 */
    uint32_t unknown_34;        /* 0x34 */
    uint32_t unknown_38;        /* 0x38 */
    uint32_t unknown_3c;        /* 0x3c */
} SoftCursorFields;

/* constructor: base initialisation, then the soft cursor's own fields */
GAME_FN(0x54b480, THISCALL, uint32_t *, SoftCursor_Construct, (uint32_t *self)) {
    SoftCursorFields *cursor = (SoftCursorFields *)self;
    CALL(OverHook_Construct, self);
    cursor->layer_vtable = ADDR(LayerRef_Vtable);
    cursor->unknown_18 = 0;
    cursor->unknown_20 = 0;
    cursor->unknown_1c = 0;
    cursor->vtable = ADDR(SoftCursor_Vtable);
    cursor->unknown_10 = 0;
    cursor->unknown_11 = 1;
    cursor->unknown_04 = 0;
    cursor->unknown_08 = 0;
    cursor->hwnd = CALL(WinApp_GetCurrentWindow);
    cursor->unknown_28 = 0;
    cursor->unknown_2c = 0;
    cursor->unknown_30 = 0;
    cursor->unknown_34 = 0;
    cursor->unknown_3c = 0;
    cursor->unknown_38 = 0;
    return self;
}

/* destructor: restores the vtables, hides the cursor, releases the shared-ref member at +0x14, then the base cleanup */
GAME_FN(0x54b510, THISCALL, uint32_t, SoftCursor_Destruct, (void *self)) {
    FIELD(uint32_t, self, 0) = ADDR(SoftCursor_Vtable);
    CALL(SoftCursor_SetActive, self, 0);

    SharedRef *ref = (SharedRef *)((uint8_t *)self + 0x14);
    ref->vtbl = ADDR(LayerRef_Vtable);
    if (ref->next) {
        if (ref->next == ref) {
            uint32_t *obj = ref->obj;
            if (obj) {
                CALL_THIS(*(uint32_t *)obj[0], obj, 1);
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
    return CALL(OverHook_Destruct, self);
}

/* Stores whether the software cursor is in use and tells the drawer to hide it when not. */
GAME_FN(0x54b5c0, THISCALL, void, SoftCursor_SetActive, (void *self, uint32_t active)) {
    if (FIELD(uint8_t, self, 0x10) != (uint8_t)active) {
        FIELD(uint8_t, self, 0x10) = (uint8_t)active;
        CALL(SoftCursor_SetHidden, self, (uint8_t)active == 0);
    }
}

/* sets the hidden flag at +0x11; when it changes, tells the thread's window to show or hide the cursor */
GAME_FN(0x54b5e0, THISCALL, void, SoftCursor_SetHidden, (uint8_t *self, uint32_t value)) {
    uint8_t hidden = (uint8_t)value;
    if (self[0x11] != hidden) {
        self[0x11] = hidden;
        uint32_t show = (hidden == 0);
        uint32_t app = CALL_STD(AT_ThreadTable_GetApp, show);
        CALL(Window_HideCursor, app + 0x14, show);
    }
}

/* the part of the cursor object this function uses */
typedef struct SoftCursor {
    uint32_t unknown_00;    /* 0x00 */
    int32_t offset_x;       /* 0x04  the mouse position is measured from here */
    int32_t offset_y;       /* 0x08 */
    uint32_t unknown_0c;    /* 0x0c */
    uint8_t visible;        /* 0x10 */
    uint32_t unknown_14;    /* 0x14 */
    uint32_t image;         /* 0x18  handed to the draw call */
    uint32_t unknown_1c;    /* 0x1c */
    uint32_t unknown_20;    /* 0x20 */
    uint32_t window;        /* 0x24  HWND */
    int32_t draw_offset_x;  /* 0x28 */
    int32_t draw_offset_y;  /* 0x2c */
    int32_t x;              /* 0x30 */
    int32_t y;              /* 0x34 */
    int32_t base_y;         /* 0x38 */
    int32_t base_x;         /* 0x3c */
} SoftCursor;
_Static_assert(offsetof(SoftCursor, window) == 0x24, "SoftCursor.window");
_Static_assert(offsetof(SoftCursor, base_x) == 0x3c, "SoftCursor.base_x");

typedef struct Point32 {
    int32_t x;
    int32_t y;
} Point32;

/* Follows the mouse, hides over the menu or outside the window. */
GAME_FN(0x54b610, THISCALL, void, SoftCursor_Draw, (SoftCursor *self, uint8_t *target)) {
    Point32 client_origin;
    Point32 mouse;
    Point32 menu_mouse;

    if (!self->visible)
        return;
    client_origin.x = 0;
    client_origin.y = 0;
    WIN32(GetCursorPos, &mouse);

    if (!(uint8_t)CALL(Window_GetFullscreen)) {
        WIN32(ClientToScreen, self->window, &client_origin);
        if (mouse.y - client_origin.y < 0 || WIN32(GetActiveWindow) != self->window) {
            CALL(SoftCursor_SetHidden, self, 1);
            return;
        }
    } else {
        int32_t menu_height = 0;
        WIN32(GetCursorPos, &menu_mouse);
        uint32_t display = CALL(ThreadTable_GetCanvasDisplay);
        if (display != 0)
            menu_height = CALL(Window_GetShownMenu, display);
        display = CALL(ThreadTable_GetDisplay);
        if (display != 0)
            menu_height = CALL(Display_GetMenuHeight, display);
        if (menu_mouse.y >= 0 && menu_mouse.y < menu_height) {
            CALL(SoftCursor_SetHidden, self, 1);
            return;
        }
    }
    CALL(SoftCursor_SetHidden, self, 0);

    int32_t dx = mouse.x - self->offset_x - client_origin.x;
    int32_t dy = mouse.y - self->offset_y - client_origin.y;
    self->x = self->base_x + dx;
    self->y = self->base_y + dy;
    self->draw_offset_x = dx;
    self->draw_offset_y = dy;
    VCALL(target, 0x4c, self->image, dx, dy, 0, 0, 0);
}
