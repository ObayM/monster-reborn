#include "../decomp.h"

typedef struct Point32 {
    int32_t x; /* 0x00 */
    int32_t y; /* 0x04 */
} Point32;
_Static_assert(offsetof(Point32, x) == 0 && offsetof(Point32, y) == 4, "Point32");

/* Follows the mouse, hides over the menu or outside the window. */
GAME_FN(0x54b610, THISCALL, void, SoftCursor_Draw, (uint8_t *self, uint8_t *target)) {
    Point32 origin;
    Point32 cursor;
    Point32 cursor2;

    if (FIELD(uint8_t, self, 0x10) == 0) {
        return;
    }

    origin.x = 0;
    origin.y = 0;

    WIN32(GetCursorPos, (uint32_t)&cursor);

    if ((uint8_t)CALL(Window_GetFullscreen) == 0) {
        uint32_t hwnd = FIELD(uint32_t, self, 0x24);
        WIN32(ClientToScreen, hwnd, (uint32_t)&origin);

        {
            uint32_t diff = (uint32_t)cursor.y - (uint32_t)origin.y;
            if ((int32_t)diff < 0) {
                (void)CALL(SoftCursor_SetHidden, self, 1);
                return;
            }
        }

        if (WIN32(GetActiveWindow) != FIELD(uint32_t, self, 0x24)) {
            (void)CALL(SoftCursor_SetHidden, self, 1);
            return;
        }
    } else {
        uint32_t limit = 0;
        uint32_t obj;

        WIN32(GetCursorPos, (uint32_t)&cursor2);

        obj = CALL(ThreadTable_GetCanvasDisplay);
        if (obj != 0) {
            limit = CALL(Window_GetShownMenu, (void *)obj);
        }

        obj = CALL(ThreadTable_GetDisplay);
        if (obj != 0) {
            limit = CALL(Display_GetMenuHeight, (void *)obj);
        }

        if (cursor2.y >= 0 && cursor2.y < (int32_t)limit) {
            (void)CALL(SoftCursor_SetHidden, self, 1);
            return;
        }
    }

    (void)CALL(SoftCursor_SetHidden, self, 0);

    {
        uint32_t dx = (uint32_t)cursor.x - FIELD(uint32_t, self, 0x4);
        uint32_t dy = (uint32_t)cursor.y - FIELD(uint32_t, self, 0x8);
        uint32_t value;
        uint32_t vtable;
        uint32_t fn;

        dx -= (uint32_t)origin.x;
        dy -= (uint32_t)origin.y;

        value = FIELD(uint32_t, self, 0x3c) + dx;
        FIELD(uint32_t, self, 0x30) = value;

        value = FIELD(uint32_t, self, 0x38) + dy;
        FIELD(uint32_t, self, 0x34) = value;

        FIELD(uint32_t, self, 0x28) = dx;
        FIELD(uint32_t, self, 0x2c) = dy;

        vtable = FIELD(uint32_t, target, 0);
        fn = FIELD(uint32_t, (uint8_t *)vtable, 0x4c);
        (void)CALL_THIS(fn, target, FIELD(uint32_t, self, 0x18), dx, dy, 0, 0, 0);
    }
}
