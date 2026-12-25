#include "../types/display.h"

typedef struct Rect32 {
    int32_t left;   /* 0x00 */
    int32_t top;    /* 0x04 */
    int32_t right;  /* 0x08 */
    int32_t bottom; /* 0x0c */
} Rect32;
_Static_assert(offsetof(Rect32, left) == 0 && offsetof(Rect32, top) == 4 &&
               offsetof(Rect32, right) == 8 && offsetof(Rect32, bottom) == 0xc, "Rect32");

/* walks top-level windows, feeds small-enough qualifying rects to a collector, then checks the collected count */
GAME_FN(0x4a9670, THISCALL, uint32_t, Display_CollectOwnedWindows, (Display *self, Vector *rects)) {
    uint32_t hwnd = WIN32(GetTopWindow, 0); /* GetTopWindow(NULL) */
    while (hwnd != 0) {
        if ((uint8_t)CALL(Display_OwnsWindow, self, hwnd) != 0) {
            Rect32 rect;
            WIN32(GetWindowRect, hwnd, &rect);
            if (rect.right > 0 && rect.bottom > 0) {
                int32_t max_width = self->width;
                int32_t max_height = self->height;
                if (rect.left <= max_width && rect.top <= max_height) {
                    int32_t rect_width = (int32_t)((uint32_t)rect.right - (uint32_t)rect.left);
                    int32_t rect_height = (int32_t)((uint32_t)rect.bottom - (uint32_t)rect.top);
                    if (rect_width <= max_width && rect_height <= max_height) {
                        CALL(Vector_InsertRectRefs, rects, (uint32_t)rects->last, 1, &rect);
                    }
                }
            }
        }
        hwnd = WIN32(GetWindow, hwnd, 2); /* GetWindow(hwnd, GW_HWNDNEXT) */
        if (hwnd == self->window) break;
    }
    if (rects->first == 0) return 1;
    {
        uint32_t bytes = (uint32_t)rects->last - (uint32_t)rects->first;
        uint32_t count = (bytes >> 4) | ((int32_t)bytes < 0 ? 0xF0000000u : 0u); /* sar eax, 4 */
        return (count & 0xFFFFFF00u) | (count == 0 ? 1u : 0u);
    }
}
