/* Things the display calls every frame */
#include "../types/frame_hook.h"

/* constructor: installs vtable Hook_Vtable, zeroes two fields, sets a flag byte */
GAME_FN(0x549010, THISCALL, Hook *, Hook_Construct, (Hook *self)) {
    self->vtbl = ADDR(Hook_Vtable);
    self->unknown_04 = 0;
    self->unknown_08 = 0;
    self->enabled = 1;
    return self;
}

GAME_DELETE(0x549030, Hook_Delete, Hook_Destruct)

/* installs the vtable at offset 0 of the object */
GAME_FN(0x549050, THISCALL, void, Hook_Destruct, (Hook *self)) {
    self->vtbl = ADDR(Hook_Vtable);
}

/* Calls the drawing method with the display's back surface. */
GAME_FN(0x549060, THISCALL, uint32_t, Hook_DrawOnDisplay, (Hook *self, uint32_t value)) {
    return VCALL(self, HOOK_DRAW, value + 0x120);
}

/* forwards a pointer (or, if null, a null argument) to the virtual method at vtable offset 0x10 */
GAME_FN(0x549080, THISCALL, uint32_t, Hook_DrawOnDisplaySurface, (Hook *self, uint32_t param)) {
    return VCALL(self, HOOK_DRAW, param ? param + 4 : 0);
}

/* Joins the display's list drawn before the GDI text. */
GAME_FN(0x5490a0, THISCALL, uint32_t *, UnderHook_Construct, (Hook *self)) {
    CALL(Hook_Construct, self);
    self->vtbl = ADDR(UnderHook_Vtable);

    uint32_t display = CALL(ThreadTable_GetDisplay);
    if (display != 0) {
        CALL(List_PushBack, (uint32_t *)(display + 0x1bc), self);
    }

    display = CALL(ThreadTable_GetCanvasDisplay);
    if (display != 0) {
        CALL(List_PushBack, (uint32_t *)(display + 0x3c), self);
    }

    return (uint32_t *)self;
}

GAME_DELETE(0x549110, UnderHook_Delete, UnderHook_Destruct)

/* removes itself from the current thread's two hook lists, then runs the base destructor */
GAME_FN(0x549130, THISCALL, uint32_t, UnderHook_Destruct, (Hook *self)) {
    ((Hook *)self)->vtbl = ADDR(UnderHook_Vtable);

    uint32_t display = CALL(ThreadTable_GetDisplay);
    if (display != 0) {
        CALL(List_RemoveAllByValue, (uint32_t *)(display + 0x1bc), (uint32_t)self);
    }

    uint32_t canvas = CALL(ThreadTable_GetCanvasDisplay);
    if (canvas != 0) {
        CALL(List_RemoveAllByValue, (uint32_t *)(canvas + 0x3c), (uint32_t)self);
    }

    return CALL(Hook_Destruct, (uint32_t *)self);
}

/* Joins the display's list drawn after the GDI text. */
GAME_FN(0x5491a0, THISCALL, void *, OverHook_Construct, (void *self)) {
    CALL(Hook_Construct, self);
    ((Hook *)self)->vtbl = ADDR(OverHook_Vtable);

    uint32_t display = CALL(ThreadTable_GetDisplay);
    if (display != 0) {
        CALL(List_PushBack, (uint32_t *)(display + 0x1c8), (uint32_t)self);
    }

    uint32_t canvas = CALL(ThreadTable_GetCanvasDisplay);
    if (canvas != 0) {
        CALL(List_PushBack, (uint32_t *)(canvas + 0x48), (uint32_t)self);
    }

    return self;
}

GAME_DELETE(0x549210, OverHook_Delete, OverHook_Destruct)

/* removes itself from the current thread's two hook lists, then runs the base destructor */
GAME_FN(0x549230, THISCALL, uint32_t, OverHook_Destruct, (uint32_t *self)) {
    *(uint32_t *)self = ADDR(OverHook_Vtable);

    uint32_t display = CALL(ThreadTable_GetDisplay);
    if (display != 0) {
        CALL(List_RemoveAllByValue, (uint32_t *)(display + 0x1c8), (uint32_t)self);
    }

    uint32_t canvas = CALL(ThreadTable_GetCanvasDisplay);
    if (canvas != 0) {
        CALL(List_RemoveAllByValue, (uint32_t *)(canvas + 0x48), (uint32_t)self);
    }

    return CALL(Hook_Destruct, self);
}

/* Joins the display's list that draws with a device context. */
GAME_FN(0x5492a0, THISCALL, uint32_t, GdiHook_Construct, (uint32_t *self)) {
    CALL(Hook_Construct, self);
    *(uint32_t *)self = ADDR(GdiHook_Vtable);

    uint32_t display = CALL(ThreadTable_GetDisplay);
    if (display != 0) {
        CALL(List_PushBack, (uint32_t *)(display + 0x1d4), (uint32_t)self);
    }

    uint32_t canvas = CALL(ThreadTable_GetCanvasDisplay);
    if (canvas != 0) {
        CALL(List_PushBack, (uint32_t *)(canvas + 0x54), (uint32_t)self);
    }

    return (uint32_t)self;
}

GAME_DELETE(0x549310, GdiHook_Delete, GdiHook_Destruct)

/* removes itself from the current thread's two hook lists, then runs the base destructor */
GAME_FN(0x549330, THISCALL, uint32_t, GdiHook_Destruct, (uint32_t *self)) {
    *(uint32_t *)self = ADDR(GdiHook_Vtable);

    uint32_t display = CALL(ThreadTable_GetDisplay);
    if (display != 0) {
        CALL(List_RemoveAllByValue, (uint32_t *)(display + 0x1d4), (uint32_t)self);
    }

    uint32_t canvas = CALL(ThreadTable_GetCanvasDisplay);
    if (canvas != 0) {
        CALL(List_RemoveAllByValue, (uint32_t *)(canvas + 0x54), (uint32_t)self);
    }

    return CALL(Hook_Destruct, self);
}

/* the count at this+8 is zero */
GAME_FN(0x549440, THISCALL, uint32_t, HookList_IsEmpty, (uint32_t *self)) {
    return (int32_t)self[2] == 0;
}

/* call virtual slot 2 of every item in the list whose flag at +0xc is set */
typedef struct ListNode ListNode;

struct ListNode {
    ListNode *next; /* 0x00 */
    ListNode *prev; /* 0x04 */
    uint32_t *item;        /* 0x08 */
};
_Static_assert(offsetof(ListNode, item) == 8, "ListNode");

GAME_FN(0x549450, THISCALL, void, HookList_Draw, (void *self, uint32_t arg)) {
    ListNode *sentinel = FIELD(ListNode *, self, 4);
    for (ListNode *node = sentinel->next; node != FIELD(ListNode *, self, 4); node = node->next) {
        uint32_t *item = node->item;
        if (FIELD(uint8_t, item, 0xc) != 0)
            CALL_THIS(((uint32_t *)item[0])[2], item, arg);
    }
}

GAME_FN(0x549490, THISCALL, void, HookList_DrawGdi, (uint8_t *self, uint32_t arg)) {
    ListNode *sentinel = *(ListNode **)(self + 4);
    for (ListNode *node = sentinel->next; node != *(ListNode **)(self + 4); node = node->next) {
        uint32_t *obj = node->item;
        if (FIELD(uint8_t, obj, 0xc) != 0)
            CALL_THIS(*(uint32_t *)obj[0], obj, arg);
    }
}
