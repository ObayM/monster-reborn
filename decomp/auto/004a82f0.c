#include "../types/display.h"

/* Makes a DirectDraw clipper for the window and sets it on the surface. */
GAME_FN(0x4a82f0, THISCALL, uint32_t, Clipper_Attach, (uint32_t self, uint32_t surface, uint32_t window)) {
    uint32_t thread = CALL(ThreadTable_GetDisplay);
    uint32_t ddraw = *(uint32_t *)(thread + 8);
    if (ddraw == 0) {
        return 1;
    }

    ComHolder *holder = (ComHolder *)self;
    uint32_t vtbl = *(uint32_t *)ddraw;
    uint32_t query_interface = *(uint32_t *)(vtbl + 0x10);
    uint32_t result = CALL_STD(query_interface, ddraw, 0, &holder->com, 0);
    if (result != 0) {
        return 2;
    }

    uint32_t clipper = holder->com;
    vtbl = *(uint32_t *)clipper;
    uint32_t set_window = *(uint32_t *)(vtbl + 0x20);
    result = CALL_STD(set_window, clipper, 0, window);
    if (result != 0) {
        return 3;
    }

    uint32_t manager = CALL(Surface_GetDirectDraw, surface);
    vtbl = *(uint32_t *)manager;
    uint32_t set_clipper = *(uint32_t *)(vtbl + 0x70);
    result = CALL_STD(set_clipper, manager, holder->com);
    return (result != 0) ? 4 : 0;
}
