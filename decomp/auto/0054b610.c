#include "../types/std.h"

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
