/* DirectDraw screen, mode changes, presenting, window messages */
#include "../types/display.h"
#include "../types/win_app.h"

GAME_EMPTY_INIT(0x4a8290, Clipper_StaticInit)
GAME_EMPTY_INIT(0x4a82c0, Display_StaticInit)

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

/* stores a byte into the global at Display_EmulationOnly */
GAME_FN(0x4a8360, CDECLCALL, void, Display_SetEmulationOnly, (uint32_t emulation_only)) {
    Display_EmulationOnly = (uint8_t)emulation_only;
}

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

/* clears a shared array's ring and installs a fresh buffer of count elements of elemsz bytes */
static void SharedArray_Init(SharedArray *arr, uint32_t bytes, uint32_t count, uint32_t elemsz) {
    arr->prev = NULL;
    arr->next = NULL;
    uint32_t data = CALL(Mem_Alloc, bytes);
    /* the original re-reads next here; Mem_Alloc could have written it */
    if (arr->next != NULL) {
        if (arr->next == arr) {
            CALL(Mem_Free, arr->data);
        } else {
            arr->next->prev = arr->prev;
            arr->prev->next = arr->next;
        }
        arr->prev = NULL;
        arr->next = NULL;
    }
    arr->data = NULL;
    arr->count = 0;
    if (data != 0) {
        arr->data = (uint8_t *)data;
        arr->stride = elemsz;
        arr->prev = arr;
        arr->next = arr;
        arr->count = count;
    }
}

GAME_FN(0x4a85b0, THISCALL, void, RectList_Reserve, (RectList *self, uint32_t n)) {
    uint32_t count = n + 1;
    SharedArray_Init(&self->work, count << 4, count, 0x10);
    SharedArray_Init(&self->scores, count * 4, count, 4);
    self->merge_count = n;
}

/* takes the array off its ring, the last one there frees the data */
static inline void LeaveArray(SharedArray *array, uint32_t vtable) {
    array->vtbl = vtable;
    SharedArray *next = array->next;
    if (next != 0) {
        if (next == array) {
            CALL(Mem_Free, array->data);
        } else {
            next->prev = array->prev;
            array->prev->next = array->next;
        }
        array->prev = 0;
        array->next = 0;
    }
    array->data = 0;
    array->count = 0;
    array->vtbl = ADDR(PacketBase_Vtable);
}

/* Destroys the rectangle refs and frees the vector, then both arrays. */
GAME_FN(0x4a86c0, THISCALL, void, RectList_Destruct, (RectList *self)) {
    self->vtbl = ADDR(RectList_Vtable);
    SharedRef *end = (SharedRef *)self->rects.last;
    for (SharedRef *ref = (SharedRef *)self->rects.first; ref != end; ref++)
        VCALL(ref, 0, 0);
    CALL(Mem_Free, self->rects.first);
    self->rects.first = 0;
    self->rects.last = 0;
    self->rects.end = 0;

    LeaveArray(&self->scores, ADDR(ScoreArray_Vtable));
    LeaveArray(&self->work, ADDR(RectArray_Vtable));
}

GAME_DELETE(0x4a87c0, RectList_Delete, RectList_Destruct)
GAME_DELETE(0x4a87e0, Display_Delete, Display_Destruct)

/* destructor: tears down the three hook lists, the dirty rectangles and the sub-objects of a Display */
GAME_FN(0x4a8800, THISCALL, uint32_t, Display_Destruct, (Display *self)) {
    uint32_t node, popped, next;
    uint32_t sentinel, *link;
    DisplayHooks *hooks;
    RectList *dirty;

    self->vtbl = ADDR(Display_Vtable);
    CALL(Timer_EndPeriod);
    CALL(WindowHandlers_RemoveForCurrentThread, self);
    CALL(ThreadTable_ClearDisplay, self);

    dirty = &self->dirty;
    dirty->vtbl = ADDR(RectList_Vtable);
    CALL(Vector_DestroyAll, &dirty->rects);
    dirty->scores.vtbl = ADDR(ScoreArray_Vtable);
    CALL(SharedBuffer_Release, &dirty->scores);
    dirty->scores.vtbl = ADDR(PacketBase_Vtable);
    dirty->work.vtbl = ADDR(RectArray_Vtable);
    CALL(SharedBuffer_Release, &dirty->work);
    dirty->work.vtbl = ADDR(PacketBase_Vtable);

    /* dc_painters */
    hooks = &self->dc_painters;
    sentinel = hooks->head;
    node = *(uint32_t *)sentinel;
    while (node != sentinel) {
        link = (uint32_t *)CALL(List_PopHead, &node, &popped, 0);
        CALL(WindowHandlers_RemoveNode, hooks, &next, *link);
    }
    CALL(Mem_Free, hooks->head);
    hooks->head = 0;
    hooks->count = 0;

    /* after_dc */
    hooks = &self->after_dc;
    sentinel = hooks->head;
    node = *(uint32_t *)sentinel;
    while (node != sentinel) {
        link = (uint32_t *)CALL(List_PopHead, &node, &popped, 0);
        CALL(WindowHandlers_RemoveNode, hooks, &next, *link);
    }
    CALL(Mem_Free, hooks->head);
    hooks->head = 0;
    hooks->count = 0;

    /* before_dc, walked in place without popping */
    hooks = &self->before_dc;
    sentinel = hooks->head;
    node = *(uint32_t *)sentinel;
    while (node != sentinel) {
        uint32_t current = node;
        node = *(uint32_t *)current;
        CALL(WindowHandlers_RemoveNode, hooks, &popped, current);
    }
    CALL(Mem_Free, hooks->head);
    hooks->head = 0;
    hooks->count = 0;

    CALL(Clipper_Destruct, &self->clipper);
    CALL(Surface_Destruct, &self->back);
    CALL(Surface_Destruct, &self->staging);
    CALL(Surface_Destruct, &self->primary);
    return CALL(DirectDraw_Destruct, &self->ddraw);
}

/* 0 when the window has no menu. */
GAME_FN(0x4a89f0, THISCALL, uint32_t, Display_GetMenuHeight, (Display *self)) {
    uint32_t menu = WIN32(GetMenu, self->window);
    if (menu != 0) {
        return self->menu_height;
    }
    return 0;
}

/* marks the surfaces as lost, and if DirectDraw exists, releases the staging and primary surfaces and the clipper */
GAME_FN(0x4a8a10, THISCALL, void, Display_ReleaseSurfaces, (Display *self)) {
    self->changing_mode = 1;
    self->mode_was_changed = 0;
    if (self->ddraw.com != 0) {
        VCALL(&self->staging, SURFACE_RELEASE);
        CALL(Clipper_Release, &self->clipper);
        VCALL(&self->primary, SURFACE_RELEASE);
        if (self->fullscreen) {
            uint32_t ddraw = self->ddraw.com;
            CALL_STD(FIELD(uint32_t, FIELD(uint32_t, ddraw, 0), 0x50), ddraw, self->window, 8);
            ddraw = self->ddraw.com;
            CALL_STD(FIELD(uint32_t, FIELD(uint32_t, ddraw, 0), 0x4c), ddraw);
        }
    }
}

/* Commits a pending mode change: sets the cooperative level, remakes the primary, clipper and back buffer, and stores the new mode */
GAME_FN(0x4a8a70, THISCALL, void, Display_CreateSurfaces, (Display *display, uint32_t width, uint32_t height, uint32_t fullscreen, uint32_t depth)) {
    uint32_t *ddraw;
    uint32_t result;
    uint8_t go_fullscreen;
    uint8_t palette;
    Surface *primary;
    ComHolder *clipper;

    if (display->changing_mode == 0) return;
    ddraw = (uint32_t *)display->ddraw.com;
    if (ddraw == NULL) return;
    go_fullscreen = (uint8_t)fullscreen;
    if (go_fullscreen == 0) {
        result = CALL_STD(((uint32_t *)*ddraw)[0x50 / 4], ddraw, display->window, 8);
        if (result != 0) return;
    } else {
        result = CALL_STD(((uint32_t *)*ddraw)[0x50 / 4], ddraw, display->window, 0x11);
        if (result != 0) return;
        ddraw = (uint32_t *)display->ddraw.com;
        result = CALL_STD(((uint32_t *)*ddraw)[0x54 / 4], ddraw, width, height, depth);
        if (result != 0) return;
    }
    {
        uint8_t was_fullscreen = display->fullscreen;
        uint8_t changed = (was_fullscreen == go_fullscreen && was_fullscreen == 0) ? 0 : 1;
        display->mode_was_changed |= changed;
    }
    primary = &display->primary;
    display->fullscreen = go_fullscreen;
    /* go_fullscreen already holds the mode; the slot doubles as the create flag for the surfaces */
    *(uint8_t *)&fullscreen = 0;
    result = CALL(Surface_CreatePrimary, primary, &fullscreen, width, height);
    if (result != 0) return;
    clipper = &display->clipper;
    CALL(Clipper_Release, clipper);
    if (go_fullscreen == 0) {
        result = CALL(Clipper_Attach, clipper, primary, display->window);
        if (result != 0) return;
    }
    palette = (uint8_t)(display->primary.format == PIXELS_PALETTE);
    if (palette) display->back.use_dib = 1;
    result = CALL(Surface_CreateBackBuffer, &display->back, primary, &fullscreen);
    if (result != 0) return;
    if (palette) {
        Surface *staging = &display->staging;
        CALL_THIS(((uint32_t *)display->staging.vtbl)[0xe0 / 4], staging, width, height, 0, 1);
    }
    Window_Fullscreen = go_fullscreen;
    result = CALL(ThreadTable_GetApp);
    CALL(Window_UpdateMode, result + 0x14);
    display->changing_mode = 0;
    display->depth = depth;
    display->width = width;
    display->height = height;
}

/* Applies a finished mode change to the window; returns 1 when there was nothing to do */
GAME_FN(0x4a8be0, THISCALL, uint32_t, Display_FinishModeChange, (Display *self)) {
    if (self->ddraw.com == 0) return 1;
    if (self->changing_mode != 0) return 1;
    if (self->mode_was_changed != 0) WIN32(Sleep, 0x1f4);
    CALL(Display_ReadColorDepth);

    uint32_t app = CALL(ThreadTable_GetApp);
    CALL(Cursor_SetVisible, app + 0x14, self->fullscreen == 0);

    app = CALL(ThreadTable_GetApp);
    CALL(Window_SetSize, app + 0x14, self->width, self->height);

    CALL(ThreadTable_GetApp);
    Window_Fullscreen = self->fullscreen;

    app = CALL(ThreadTable_GetApp);
    CALL(Window_UpdateMode, app + 0x14);

    CALL(Surface_RestoreAll);
    CALL(Palette_BuildNearest);
    return 0;
}

/* Lets go of the surfaces and makes them again, twice for a fullscreen change; 2 means it failed */
GAME_FN(0x4a8c70, THISCALL, uint32_t, Display_ChangeMode, (Display *self, uint32_t fullscreen)) {
    if (self->ddraw.com == 0) return 1;
    CALL(Display_ReleaseSurfaces, self);
    if ((uint8_t)fullscreen != 0)
        CALL(Display_CreateSurfaces, self, self->width, self->height, 1, self->depth);
    CALL(Display_CreateSurfaces, self, self->width, self->height, 0, 0);
    return CALL(Display_FinishModeChange, self) != 0 ? 2 : 0;
}

/* Keeps its settings and starts */
GAME_FN(0x4a8cd0, THISCALL, uint32_t, Display_SetMode,
    (Display *self, uint32_t fullscreen, uint32_t width, uint32_t height, uint32_t depth))
{
    if (width != 0) self->width = width;
    if (height != 0) self->height = height;
    self->depth = depth != 0 ? depth : 0x10;
    CALL(Display_ChangeMode, self, fullscreen);
    return 0;
}

GAME_FN(0x4a8d20, THISCALL, void, Display_GetSize, (Display *self, uint32_t *out_width, uint32_t *out_height)) {
    *out_width = self->width;
    *out_height = self->height;
}

GAME_FN(0x4a8d40, THISCALL, uint8_t, Display_IsFullscreen, (Display *self)) {
    return self->fullscreen;
}

/* asks the primary surface's DirectDraw object to restore itself, then puts the screen mode back */
GAME_FN(0x4a8d50, THISCALL, uint32_t, Display_RestoreIfLost, (Display *self))
{
    uint32_t ddraw = CALL(Surface_GetDirectDraw, &self->primary);
    if (ddraw == 0)
        return 0;
    uint32_t vtbl = FIELD(uint32_t, (void *)ddraw, 0);
    uint32_t restore = FIELD(uint32_t, (void *)vtbl, 0x60);
    if (CALL_THIS(restore, vtbl, ddraw) == 0)
        return 0;
    return CALL(Display_ChangeMode, self, self->fullscreen);
}

/* Presents a set of rectangles when the subsystem is active; after activation first pumps messages and restores the surfaces */
GAME_FN(0x4a8d90, THISCALL, void, Display_PresentRects, (Display *self, RectList *rects, uint32_t unused)) {
    if (rects == NULL) return;
    WinApp *app = (WinApp *)CALL(ThreadTable_GetApp);
    if (app->busy != 0) return;

    if (self->lost != 0) {
        app = (WinApp *)CALL(ThreadTable_GetApp);
        if ((uint8_t)CALL(WinApp_PumpMessages, app) != 0) {
            CALL(Display_RestoreIfLost, self);
            self->lost = 0;
        }
        return;
    }
    if (CALL(Surface_GetDirectDraw, &self->primary) == 0) return;
    CALL(Display_ShowMenuBar, self);
    int32_t count = rects->count;
    for (int32_t i = 0; i < count; i++) {
        CALL(Display_Present, self, (int32_t *)(rects->work.data + i * 0x10));
    }
}

/* Draws the frame through the hook lists and presents it, or waits while the screen is lost */
GAME_FN(0x4a8e20, THISCALL, void, Display_Update, (Display *self, int32_t *rects, uint32_t draw_hooks)) {
    self->menu_shown = 0;
    WinApp *app = (WinApp *)CALL(ThreadTable_GetApp);
    if (app->busy != 0) return;
    if (self->lost != 0) {
        app = (WinApp *)CALL(ThreadTable_GetApp);
        if ((uint8_t)CALL(WinApp_PumpMessages, app) == 0) return;
        CALL(Display_RestoreIfLost, self);
        self->lost = 0;
        return;
    }
    if (CALL(Surface_GetDirectDraw, &self->primary) == 0) return;
    if ((draw_hooks & 0xff) != 0) {
        CALL(HookList_Draw, &self->before_dc, self);
        if ((CALL(HookList_IsEmpty, &self->dc_painters) & 0xff) == 0) {
            uint32_t dc = CALL(Surface_GetDC, &self->back);
            if (dc != 0) {
                CALL(HookList_DrawGdi, &self->dc_painters, dc);
                CALL(Surface_ReleaseDC, &self->back);
            }
        }
        CALL(HookList_Draw, &self->after_dc, self);
    }
    CALL(Display_ApplyFade, self, self->fade_level);
    CALL(Display_ShowMenuBar, self);
    CALL(Display_Present, self, rects);
}

/* redraws the menu bar while the cursor rests on it in a windowed game */
GAME_FN(0x4a8f00, THISCALL, void, Display_ShowMenuBar, (Display *self)) {
    int32_t cursor[2];
    if ((uint8_t)CALL(Display_IsFullscreen, self) == 0) {
        self->menu_shown = 0;
        return;
    }
    if (WIN32(GetActiveWindow) != self->window)
        return;
    WIN32(GetCursorPos, cursor);
    if (cursor[1] >= self->menu_height)
        return;
    if (WIN32(GetMenu, self->window) == 0)
        return;
    uint32_t height = self->menu_height;
    WIN32(DrawMenuBar, self->window);
    if (height != 0)
        self->menu_shown = 1;
}

/* Blits the back-buffer surface (optionally clipped to a rect, with a scroll offset) to the primary surface */
GAME_FN(0x4a8f80, THISCALL, uint32_t, Display_Present, (Display *self, int32_t *rc)) {
#define SCREEN_FN(com, slot) (*(uint32_t **)(com))[slot]
    int32_t menu_bias = 0;
    int32_t src_rect[4], dst_rect[4], screen_point[2];
    int32_t band_top[4], band_left[4], band_right[4], band_bottom[4], screen_rect[4];
    uint32_t blt_fx[25];
    uint32_t frame, screen, frame_com;
    int32_t i, top;

    if (self->menu_shown != 0) menu_bias = self->menu_height;
    screen = CALL(Surface_GetDirectDraw, &self->primary);
    if (screen == 0) return 0;
    if (self->primary.format == PIXELS_PALETTE) {
        frame = (uint32_t)&self->staging;
        CALL(Surface_BlitConvert, frame, &self->back, 0, 0, 0, 0, 0);
    } else {
        frame = (uint32_t)&self->back;
    }
    frame_com = CALL(Surface_GetDirectDraw, frame);
    if (frame_com == 0) return 0;
    WIN32(SetRect, src_rect, 0, menu_bias, self->width, self->height);
    if (rc != 0 && (rc[3] | rc[2] | rc[1] | rc[0]) == 0) return (uint32_t)rc[0];
    if (self->scroll_x == 0 && self->scroll_y == 0) {
        if ((uint8_t)CALL(Window_GetFullscreen) != 0) {
            if (rc != 0) {
                src_rect[0] = rc[0]; src_rect[1] = rc[1]; src_rect[2] = rc[2]; src_rect[3] = rc[3];
                if (rc[1] < menu_bias) src_rect[1] = menu_bias;
            }
            return CALL_STD(SCREEN_FN(screen, 7), screen, src_rect[0], src_rect[1], frame_com, src_rect, 0x10);
        }
        screen_point[0] = 0; screen_point[1] = 0;
        WIN32(ClientToScreen, self->window, screen_point);
        if (rc != 0) {
            src_rect[0] = rc[0]; src_rect[2] = rc[2]; src_rect[3] = rc[3];
            src_rect[1] = rc[1];
            if (rc[1] < menu_bias) src_rect[1] = menu_bias;
        }
        dst_rect[0] = src_rect[0]; dst_rect[1] = src_rect[1]; dst_rect[2] = src_rect[2]; dst_rect[3] = src_rect[3];
        WIN32(OffsetRect, dst_rect, screen_point[0], screen_point[1]);
        return CALL_STD(SCREEN_FN(screen, 5), screen, dst_rect, frame_com, src_rect, 0x1000000, 0);
    }
    if (rc == 0) {
        int32_t shift;
        WIN32(SetRect, dst_rect, 0, menu_bias, self->width, self->height);
        shift = self->scroll_x;
        if (shift > 0) {
            src_rect[2] = src_rect[2] - shift;
            dst_rect[0] = dst_rect[0] + shift;
        } else {
            src_rect[0] = src_rect[0] - shift;
            dst_rect[2] = dst_rect[2] + shift;
        }
        shift = self->scroll_y;
        if (shift > 0) {
            src_rect[3] = src_rect[3] - shift;
            dst_rect[1] = dst_rect[1] + shift;
        } else {
            src_rect[1] = src_rect[1] - shift;
            dst_rect[3] = dst_rect[3] + shift;
        }
        top = dst_rect[1];
        if (menu_bias != 0 && dst_rect[1] > 0) top = menu_bias;
        for (i = 0; i < 25; i++) blt_fx[i] = 0;
        blt_fx[0] = 100;                                /* DDBLTFX dwSize */
        blt_fx[20] = CALL(Surface_GetFillColor, frame); /* dwFillColor */
        WIN32(SetRect, band_top, 0, menu_bias, self->width, top);
        WIN32(SetRect, band_left, 0, dst_rect[1], dst_rect[0], dst_rect[3]);
        WIN32(SetRect, band_right, dst_rect[2], dst_rect[1], self->width, dst_rect[3]);
        WIN32(SetRect, band_bottom, 0, dst_rect[3], self->width, self->height);
        if ((uint8_t)CALL(Window_GetFullscreen) != 0) {
            CALL_STD(SCREEN_FN(screen, 5), screen, band_top, 0, 0, 0x1000400, blt_fx);
            CALL_STD(SCREEN_FN(screen, 7), screen, dst_rect[0], dst_rect[1], frame_com, src_rect, 0x10);
            CALL_STD(SCREEN_FN(screen, 5), screen, band_left, 0, 0, 0x1000400, blt_fx);
            CALL_STD(SCREEN_FN(screen, 5), screen, band_right, 0, 0, 0x1000400, blt_fx);
            return CALL_STD(SCREEN_FN(screen, 5), screen, band_bottom, 0, 0, 0x1000400, blt_fx);
        }
        screen_point[0] = 0; screen_point[1] = 0;
        WIN32(ClientToScreen, self->window, screen_point);
        WIN32(OffsetRect, band_top, screen_point[0], screen_point[1]);
        CALL_STD(SCREEN_FN(screen, 5), screen, band_top, 0, 0, 0x1000400, blt_fx);
        screen_rect[0] = dst_rect[0]; screen_rect[1] = dst_rect[1]; screen_rect[2] = dst_rect[2]; screen_rect[3] = dst_rect[3];
        WIN32(OffsetRect, screen_rect, screen_point[0], screen_point[1]);
        CALL_STD(SCREEN_FN(screen, 5), screen, screen_rect, frame_com, src_rect, 0x1000000, 0);
        WIN32(OffsetRect, band_left, screen_point[0], screen_point[1]);
        CALL_STD(SCREEN_FN(screen, 5), screen, band_left, 0, 0, 0x1000400, blt_fx);
        WIN32(OffsetRect, band_right, screen_point[0], screen_point[1]);
        CALL_STD(SCREEN_FN(screen, 5), screen, band_right, 0, 0, 0x1000400, blt_fx);
        WIN32(OffsetRect, band_bottom, screen_point[0], screen_point[1]);
        return CALL_STD(SCREEN_FN(screen, 5), screen, band_bottom, 0, 0, 0x1000400, blt_fx);
    }
    src_rect[0] = rc[0]; src_rect[1] = rc[1]; src_rect[2] = rc[2]; src_rect[3] = rc[3];
    dst_rect[0] = rc[0]; dst_rect[1] = rc[1]; dst_rect[2] = rc[2]; dst_rect[3] = rc[3];
    if ((uint8_t)CALL(Window_GetFullscreen) != 0) {
        int32_t x = self->scroll_x;
        int32_t y = self->scroll_y;
        int32_t right, bottom, d;
        WIN32(SetRect, screen_rect, 0, menu_bias, self->width, self->height);
        right = x - src_rect[0] + src_rect[2];
        bottom = y - src_rect[1] + src_rect[3];
        if (right < screen_rect[0]) return (uint32_t)right;
        if (bottom < screen_rect[1]) return (uint32_t)right;
        if (x >= screen_rect[2]) return (uint32_t)right;
        if (y >= screen_rect[3]) return (uint32_t)right;
        d = screen_rect[0] - x;
        if (d > 0) { src_rect[0] += d; x = screen_rect[0]; }
        d = screen_rect[1] - y;
        if (d > 0) { src_rect[1] += d; y = screen_rect[1]; }
        right -= screen_rect[2];
        if (right > 0) src_rect[2] -= right;
        bottom -= screen_rect[3];
        if (bottom > 0) src_rect[3] -= bottom;
        if (src_rect[2] <= src_rect[0]) return (uint32_t)src_rect[0];
        if (src_rect[3] <= src_rect[1]) return (uint32_t)src_rect[3];
        return CALL_STD(SCREEN_FN(screen, 7), screen, x, y, frame_com, src_rect, 0x10);
    }
    WIN32(OffsetRect, dst_rect, self->scroll_x, self->scroll_y);
    if (menu_bias != 0) {
        int32_t old_top = dst_rect[1];
        if (menu_bias > old_top) {
            dst_rect[1] = menu_bias;
            src_rect[1] = src_rect[1] + (menu_bias - old_top);
        }
    }
    screen_point[0] = 0; screen_point[1] = 0;
    WIN32(ClientToScreen, self->window, screen_point);
    WIN32(OffsetRect, dst_rect, screen_point[0], screen_point[1]);
    return CALL_STD(SCREEN_FN(screen, 5), screen, dst_rect, frame_com, src_rect, 0x1000000, 0);
#undef SCREEN_FN
}

/* walks the owner chain until it finds the game's stored window handle */
GAME_FN(0x4a9630, THISCALL, uint32_t, Display_OwnsWindow, (Display *self, uint32_t hwnd)) {
    uint32_t owner = WIN32(GetWindow, hwnd, 4); /* GW_OWNER */

    if (owner != self->window) {
        for (;;) {
            if (owner == 0) {
                return 0;
            }
            owner = WIN32(GetWindow, owner, 4); /* GW_OWNER */
            if (owner == self->window) {
                break;
            }
        }
    }
    /* original sets only AL, leaving the upper bits of the handle in EAX */
    return (owner & 0xffffff00u) | 1u;
}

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

/* fades the back surface's colors down unless the fade level says no fade */
GAME_FN(0x4a9750, THISCALL, void, Display_ApplyFade, (Display *self, uint32_t arg)) {
    if (self->fade_level != 0x100) {
        CALL(Surface_FadeRect, &self->back, arg, 0);
    }
}

typedef struct {
    uint32_t left;   /* 0x00 */
    uint32_t top;    /* 0x04 */
    uint32_t right;  /* 0x08 */
    uint32_t bottom; /* 0x0c */
} HandleMessage_Rect32;

typedef struct {
    uint32_t x; /* 0x00 */
    uint32_t y; /* 0x04 */
} Point32;

typedef struct {
    uint32_t hdc;           /* 0x00 */
    uint32_t fErase;        /* 0x04 */
    HandleMessage_Rect32 rcPaint;         /* 0x08 */
    uint32_t fRestore;      /* 0x18 */
    uint32_t fIncUpdate;    /* 0x1c */
    uint8_t rgbReserved[32];/* 0x20 */
} PaintStruct32;

typedef struct {
    uint8_t tag;      /* 0x00 */
    uint8_t pad[3];   /* 0x01 */
    uint32_t begin;   /* 0x04 */
    uint32_t end;     /* 0x08 */
    uint32_t cap;     /* 0x0c */
} PaintEnumCtx;
_Static_assert(offsetof(HandleMessage_Rect32, top) == 4 && offsetof(HandleMessage_Rect32, right) == 8 &&
               offsetof(HandleMessage_Rect32, bottom) == 0xc && sizeof(HandleMessage_Rect32) == 0x10, "Rect32");
_Static_assert(offsetof(Point32, y) == 4 && sizeof(Point32) == 8, "Point32");
_Static_assert(offsetof(PaintStruct32, fErase) == 4 &&
               offsetof(PaintStruct32, rcPaint) == 8 &&
               offsetof(PaintStruct32, fRestore) == 0x18 &&
               offsetof(PaintStruct32, fIncUpdate) == 0x1c &&
               offsetof(PaintStruct32, rgbReserved) == 0x20 &&
               sizeof(PaintStruct32) == 0x40, "PaintStruct32");
_Static_assert(offsetof(PaintEnumCtx, tag) == 0 &&
               offsetof(PaintEnumCtx, pad) == 1 &&
               offsetof(PaintEnumCtx, begin) == 4 &&
               offsetof(PaintEnumCtx, end) == 8 &&
               offsetof(PaintEnumCtx, cap) == 0xc &&
               sizeof(PaintEnumCtx) == 0x10, "PaintEnumCtx");

/* window message handler; paints and enumerates invalid regions on WM_PAINT */
GAME_FN(0x4a9780, THISCALL, uint32_t, Display_HandleMessage,
        (Display *self, uint32_t hwnd, uint32_t msg, uint32_t wparam, uint32_t lparam)) {
    if (msg <= 0x1c) {
        if (msg == 0x1c) {
            if (wparam != 0)
                self->lost = 1;
        }
        else if (msg == 0x0f) {
            if (hwnd == self->window) {
                PaintStruct32 ps = {0};
                HandleMessage_Rect32 rc;

                WIN32(BeginPaint, self->window, &ps);

                rc.left = ps.rcPaint.left;
                rc.top = ps.rcPaint.top;
                rc.right = ps.rcPaint.right;
                rc.bottom = ps.rcPaint.bottom;

                WIN32(EndPaint, self->window, &ps);

                if (self->lost != 0) {
                    uint32_t app = CALL(ThreadTable_GetApp);
                    if ((uint8_t)CALL(WinApp_PumpMessages, app) == 0)
                        return 0;
                    CALL(Display_RestoreIfLost, self);
                    self->lost = 0;
                }

                if ((uint8_t)CALL(Window_GetFullscreen) == 0) {
                    CALL(Display_Present, self, &rc);
                    return 0;
                }

                if (self->menu_shown != 0) {
                    rc.top += self->menu_height;
                    rc.bottom += self->menu_height;
                }

                RectList *dirty = &self->dirty;

                dirty->count = 0;
                CALL(Vector_EraseRefs, &dirty->rects,
                          dirty->rects.first,
                          dirty->rects.last);

                CALL(RectList_Add, dirty,
                          rc.left, rc.top, rc.right, rc.bottom, 5);

                PaintEnumCtx ctx;
                ctx.tag = (uint8_t)hwnd;
                ctx.pad[0] = 0;
                ctx.pad[1] = 0;
                ctx.pad[2] = 0;
                ctx.begin = 0;
                ctx.end = 0;
                ctx.cap = 0;

                if ((uint8_t)CALL(Display_CollectOwnedWindows, self, (uint8_t *)&ctx) != 0) {
                    CALL(Display_Present, self, &rc);
                    CALL(Mem_Free, ctx.begin);
                    return 0;
                }

                int32_t count = 0;
                if (ctx.begin != 0)
                    count = (int32_t)(ctx.end - ctx.begin) >> 4;

                if (count > 0) {
                    uint8_t *entries = (uint8_t *)ctx.begin;
                    uint32_t off = 0;

                    while (count > 0) {
                        Point32 pt;
                        pt.x = FIELD(uint32_t, entries, off + 0x00);
                        pt.y = FIELD(uint32_t, entries, off + 0x04);

                        WIN32(ScreenToClient, hwnd, &pt);

                        if (self->menu_shown != 0)
                            pt.y += self->menu_height;

                        uint32_t endY =
                            (FIELD(uint32_t, entries, off + 0x0c) -
                             FIELD(uint32_t, entries, off + 0x04)) + pt.y;
                        uint32_t endX =
                            (FIELD(uint32_t, entries, off + 0x08) -
                             FIELD(uint32_t, entries, off + 0x00)) + pt.x;

                        CALL(RectList_AddExtra, dirty, pt.x, pt.y, endX, endY);

                        off += 0x10;
                        --count;
                    }
                }

                CALL(RectList_Merge, dirty);

                VCALL(self, DISPLAY_PRESENT_RECTS, dirty, 1);

                CALL(Mem_Free, ctx.begin);
            }
        }
        else if (msg == 0x14) {
            return self->no_erase == 0 ? 1u : 0u;
        }
    }
    else if (msg == 0x211) {
        self->menu_shown = (uint8_t)CALL(Display_IsFullscreen, self);
    }
    else if (msg == 0x311) {
        CALL(Palette_BuildNearest);
    }

    return 0;
}

/* a node sharing its obj with copies on a ring: when it is alone the buffer goes away */
typedef struct RectArrayNode RectArrayNode;

struct RectArrayNode {
    uint32_t vtbl;       /* 0x00 */
    void *obj;           /* 0x04 */
    uint32_t field_08;   /* 0x08 */
    uint32_t field_0c;   /* 0x0c */
    RectArrayNode *next; /* 0x10 */
    RectArrayNode *prev; /* 0x14 */
};
_Static_assert(offsetof(RectArrayNode, next) == 0x10 &&
               offsetof(RectArrayNode, prev) == 0x14, "RectArrayNode");

GAME_FN(0x4a9a20, THISCALL, void, RectArray_Destruct, (RectArrayNode *self)) {
    self->vtbl = ADDR(RectArray_Vtable);
    if (self->next) {
        if (self->next == self) {
            CALL(Mem_Free, self->obj);
        } else {
            self->next->prev = self->prev;
            self->prev->next = self->next;
        }
        self->prev = NULL;
        self->next = NULL;
    }
    self->obj = NULL;
    self->field_0c = 0;
    self->vtbl = ADDR(PacketBase_Vtable);
}

typedef struct ScoreArrayNode ScoreArrayNode;

struct ScoreArrayNode {
    uint32_t vtbl;        /* 0x00 */
    void *obj;            /* 0x04 */
    uint32_t field_08;    /* 0x08 */
    uint32_t field_0c;    /* 0x0c */
    ScoreArrayNode *next; /* 0x10 */
    ScoreArrayNode *prev; /* 0x14 */
};
_Static_assert(offsetof(ScoreArrayNode, next) == 0x10 &&
               offsetof(ScoreArrayNode, prev) == 0x14, "ScoreArrayNode");

/* zeroes the node and leaves it alone on its ring */
GAME_FN(0x4a9a70, THISCALL, void *, ScoreArray_Construct, (ScoreArrayNode *self)) {
    self->obj = NULL;
    self->field_08 = 0;
    self->field_0c = 0;
    self->next = NULL;
    self->prev = NULL;
    self->vtbl = ADDR(ScoreArray_Vtable);
    return self;
}

GAME_FN(0x4a9a90, THISCALL, void, ScoreArray_Destruct, (ScoreArrayNode *self)) {
    self->vtbl = ADDR(ScoreArray_Vtable);
    if (self->next) {
        if (self->next == self) {
            CALL(Mem_Free, self->obj);
        } else {
            self->next->prev = self->prev;
            self->prev->next = self->next;
        }
        self->prev = NULL;
        self->next = NULL;
    }
    self->obj = NULL;
    self->field_0c = 0;
    self->vtbl = ADDR(PacketBase_Vtable);
}

GAME_DELETE(0x4a9b50, RectArray_Delete, RectArray_Destruct)
GAME_DELETE(0x4a9b70, ScoreArray_Delete, ScoreArray_Destruct)
