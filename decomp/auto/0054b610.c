#include "../decomp.h"

typedef struct Point32 {
    int32_t x; /* 0x00 */
    int32_t y; /* 0x04 */
} Point32;
_Static_assert(offsetof(Point32, x) == 0 && offsetof(Point32, y) == 4, "Point32");

/* updates cursor-relative position and notifies the target, or flags when the cursor leaves the window */
GAME_FN(0x54b610, THISCALL, void, sub_54b610, (uint8_t *self, uint8_t *target)) {
    Point32 origin;
    Point32 cursor;
    Point32 cursor2;

    if (FIELD(uint8_t, self, 0x10) == 0) {
        return;
    }

    origin.x = 0;
    origin.y = 0;

    CALL_STD(GAME_VAR(uint32_t, 0x5da27c), (uint32_t)&cursor);

    if ((uint8_t)CALL(sub_494030) == 0) {
        uint32_t hwnd = FIELD(uint32_t, self, 0x24);
        CALL_STD(GAME_VAR(uint32_t, 0x5da28c), hwnd, (uint32_t)&origin);

        {
            uint32_t diff = (uint32_t)cursor.y - (uint32_t)origin.y;
            if ((int32_t)diff < 0) {
                (void)CALL(Flag_Set, self, 1);
                return;
            }
        }

        if (CALL_STD(GAME_VAR(uint32_t, 0x5da24c)) != FIELD(uint32_t, self, 0x24)) {
            (void)CALL(Flag_Set, self, 1);
            return;
        }
    } else {
        uint32_t limit = 0;
        uint32_t obj;

        CALL_STD(GAME_VAR(uint32_t, 0x5da27c), (uint32_t)&cursor2);

        obj = CALL(ThreadTable_FindCurrent_494620);
        if (obj != 0) {
            limit = CALL(Window_GetMenuOrHandle, (void *)obj);
        }

        obj = CALL(ThreadTable_FindCurrent_494470);
        if (obj != 0) {
            limit = CALL(Window_GetMenuField, (void *)obj);
        }

        if (cursor2.y >= 0 && cursor2.y < (int32_t)limit) {
            (void)CALL(Flag_Set, self, 1);
            return;
        }
    }

    (void)CALL(Flag_Set, self, 0);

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
