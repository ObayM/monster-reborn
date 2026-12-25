#include "../types/display.h"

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
