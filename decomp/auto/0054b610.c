#include "../decomp.h"

typedef struct Point32 {
    int32_t x; /* 0x00 */
    int32_t y; /* 0x04 */
} Point32;
_Static_assert(offsetof(Point32, x) == 0 && offsetof(Point32, y) == 4, "Point32");

/* Follows the mouse, hides over the menu or outside the window. */
GAME_FN(0x54b610, THISCALL, void, SoftCursor_Draw, (uint8_t *self, uint8_t *target)) {
    Point32 client_origin;
    Point32 cursor_pos;
    Point32 menu_cursor;

    if (FIELD(uint8_t, self, 0x10) == 0) {
        return;
    }

    client_origin.x = 0;
    client_origin.y = 0;

    WIN32(GetCursorPos, (uint32_t)&cursor_pos);

    if ((uint8_t)CALL(Window_GetFullscreen) == 0) {
        WIN32(ClientToScreen, FIELD(uint32_t, self, 0x24), (uint32_t)&client_origin);

        {
            uint32_t rel_y = (uint32_t)cursor_pos.y - (uint32_t)client_origin.y;
            if ((int32_t)rel_y < 0) {
                CALL(SoftCursor_SetHidden, self, 1);
                return;
            }
        }

        if (WIN32(GetActiveWindow) != FIELD(uint32_t, self, 0x24)) {
            CALL(SoftCursor_SetHidden, self, 1);
            return;
        }
    } else {
        uint32_t menu_height = 0;
        uint32_t display;

        WIN32(GetCursorPos, (uint32_t)&menu_cursor);

        display = CALL(ThreadTable_GetCanvasDisplay);
        if (display != 0) {
            menu_height = CALL(Window_GetShownMenu, (void *)display);
        }

        display = CALL(ThreadTable_GetDisplay);
        if (display != 0) {
            menu_height = CALL(Display_GetMenuHeight, (void *)display);
        }

        if (menu_cursor.y >= 0 && menu_cursor.y < (int32_t)menu_height) {
            CALL(SoftCursor_SetHidden, self, 1);
            return;
        }
    }

    CALL(SoftCursor_SetHidden, self, 0);

    {
        uint32_t dx = (uint32_t)cursor_pos.x - FIELD(uint32_t, self, 0x4);
        uint32_t dy = (uint32_t)cursor_pos.y - FIELD(uint32_t, self, 0x8);
        uint32_t position;
        uint32_t vtable;
        uint32_t draw;

        dx -= (uint32_t)client_origin.x;
        dy -= (uint32_t)client_origin.y;

        position = FIELD(uint32_t, self, 0x3c) + dx;
        FIELD(uint32_t, self, 0x30) = position;

        position = FIELD(uint32_t, self, 0x38) + dy;
        FIELD(uint32_t, self, 0x34) = position;

        FIELD(uint32_t, self, 0x28) = dx;
        FIELD(uint32_t, self, 0x2c) = dy;

        vtable = FIELD(uint32_t, target, 0);
        draw = FIELD(uint32_t, (uint8_t *)vtable, 0x4c);
        CALL_THIS(draw, target, FIELD(uint32_t, self, 0x18), dx, dy, 0, 0, 0);
    }
}
