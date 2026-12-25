#include "../types/display.h"

/* constructor: sets up a window/app object with default 640x480x16 settings and sub-objects */
GAME_FN(0x4a8370, THISCALL, void *, Display_Construct, (Display *self)) {
    self->vtbl = ADDR(MessageHandler_Vtable);
    CALL(DirectDraw_Construct, &self->ddraw, Display_EmulationOnly);
    CALL(Surface_Construct, &self->primary);
    CALL(Surface_Construct, &self->staging);
    CALL(Surface_Construct, &self->back);
    CALL(Clipper_Construct, &self->clipper);

    self->before_dc.alloc = 0;
    uint32_t node = CALL(Mem_Alloc, 0xc);
    FIELD(uint32_t, node, 0) = node;
    FIELD(uint32_t, node, 4) = node;
    self->before_dc.head = node;
    self->before_dc.count = 0;

    self->after_dc.alloc = 0;
    self->after_dc.head = CALL_THIS(AT_List_NewNode, &self->after_dc, 0, 0);
    self->after_dc.count = 0;

    self->dc_painters.alloc = 0;
    node = CALL(Mem_Alloc, 0xc);
    FIELD(uint32_t, node, 0) = node;
    FIELD(uint32_t, node, 4) = node;
    self->dc_painters.head = node;
    self->dc_painters.count = 0;

    self->dirty.work.data = 0;
    self->dirty.work.stride = 0;
    self->dirty.work.count = 0;
    self->dirty.work.next = 0;
    self->dirty.work.prev = 0;
    self->dirty.work.vtbl = ADDR(RectArray_Vtable);
    CALL(ScoreArray_Construct, &self->dirty.scores);
    CALL(Vector_Construct, &self->dirty.rects);
    self->dirty.vtbl = ADDR(RectList_Vtable);
    CALL(RectList_Reserve, &self->dirty, 5);
    self->dirty.count = 0;
    CALL(Vector_ClearSharedRefs, &self->dirty.rects);

    self->vtbl = ADDR(Display_Vtable);
    self->width = 640;
    self->height = 480;
    self->depth = 16;
    self->fullscreen = 0;

    uint32_t with_menu[4];
    uint32_t without_menu[4];
    WIN32(SetRect, with_menu, 0, 0, 0, 0);
    WIN32(SetRect, without_menu, 0, 0, 0, 0);
    WIN32(AdjustWindowRect, with_menu, 0xc80000, 1);
    WIN32(AdjustWindowRect, without_menu, 0xc00000, 0);
    int32_t menu_height = (int32_t)(((without_menu[1] - without_menu[3]) - with_menu[1]) + with_menu[3]);

    self->scroll_x = 0;
    self->scroll_y = 0;
    self->fade_level = 0x100;
    self->menu_height = menu_height;
    self->lost = 0;
    self->no_erase = 0;
    self->window = CALL(WinApp_GetCurrentWindow);
    CALL(ThreadTable_SetDisplay, self);
    CALL(WindowHandlers_AddForCurrentThread, self);
    CALL(Surface_SetSystemMemory, &self->primary, 0);
    self->back.keep_pixels = 1;
    CALL(Blit_BuildColorTables);
    CALL(Timer_Init);
    self->menu_shown = 0;
    return self;
}
