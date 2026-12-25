/* Screen that runs one bust up between scenes */
#include "../types/bust_up.h"
#include "../types/surface.h"
#include "../types/transition.h"

GAME_EMPTY_INIT(0x417fc0, BustUpScreen_StaticInit)

/* creates the bust-up object BustUpScreen_Kind asks for and inserts a shared reference to it into the screen's list */
GAME_FN(0x417ff0, THISCALL, void, BustUpScreen_Open, (uint8_t *self)) {
    uint32_t owner = FIELD(uint32_t, self, 0x0c);
    CALL(KeyBindings_IgnoreUntilUpdate, (void *)(owner + 0x410));

    owner = FIELD(uint32_t, self, 0x0c);
    uint8_t *panel = (uint8_t *)(owner + 0x248);
    VCALL(panel, 0x18);

    uint8_t *frame = (uint8_t *)guest_frame();
    SharedRef *ref = (SharedRef *)(frame + 0x14);
    Vector *list = (Vector *)(self + 0x14);
    uint32_t kind = BustUpScreen_Kind;
    uint32_t object;

    if (kind == BUSTUPSCREEN_START) {
        object = CALL(BustUpStart_New);

        ref->obj = 0;
        ref->vtbl = ADDR(EffectRef_Vtable);
        ref->prev = 0;
        ref->next = 0;

        CALL_THIS(GAME_VAR(uint32_t, ADDR(EffectRef_Vtable) + 0x4), ref);

        if (object != 0) {
            ref->obj = (void *)object;
            ref->prev = ref;
            ref->next = ref;
        }

        CALL(Vector_InsertEffectRef, list, list->last, ref);

        ref->vtbl = ADDR(EffectRef_Vtable);
        CALL(SharedRef_Release, ref);
    } else if (kind == BUSTUPSCREEN_RESULT) {
        object = CALL(BustUpResult_New);

        ref->obj = 0;
        ref->vtbl = ADDR(EffectRef_Vtable);
        ref->prev = 0;
        ref->next = 0;

        CALL_THIS(GAME_VAR(uint32_t, ADDR(EffectRef_Vtable) + 0x4), ref);

        if (object != 0) {
            ref->obj = (void *)object;
            ref->prev = ref;
            ref->next = ref;
        }

        CALL(Vector_InsertEffectRef, list, list->last, ref);

        ref->vtbl = ADDR(EffectRef_Vtable);
        CALL(SharedRef_Release, ref);
    } else if (kind == BUSTUPSCREEN_TRIAL) {
        object = CALL(Mem_Alloc, 0xa0);
        FIELD(uint32_t, frame, 0x10) = object;
        if (object != 0)
            object = CALL(TrialPanel_Construct, (void *)object);

        ref->obj = 0;
        ref->vtbl = ADDR(EffectRef_Vtable);
        ref->prev = 0;
        ref->next = 0;

        CALL_THIS(GAME_VAR(uint32_t, ADDR(EffectRef_Vtable) + 0x4), ref);

        if (object != 0) {
            ref->obj = (void *)object;
            ref->prev = ref;
            ref->next = ref;
        }

        CALL(Vector_InsertEffectRefs, list, list->last, 1, ref);

        ref->vtbl = ADDR(EffectRef_Vtable);
        CALL(SharedRef_Release, ref);
    }
}

/* one entry of the screen's handler list: the object that runs the current bust up */
typedef struct HandlerEntry {
    uint32_t unknown_00;
    void *handler;          /* 0x04 */
    uint32_t unknown_08;
    uint32_t unknown_0c;
} HandlerEntry;

/* if no handler is active, gets the transition's 800x600 surface ready, draws the frame onto it,
 * starts the wipe and calls the next scene */
GAME_FN(0x4181d0, THISCALL, void, BustUpScreen_Draw, (void *self, uint32_t frame)) {
    Vector *handlers = (Vector *)((uint8_t *)self + 0x14);

    CALL(ScreenObject_UpdateAll, 3);
    CALL(ScreenObject_DrawAll, frame, 3);

    /* a handler is still active: leave the picture alone */
    for (HandlerEntry *entry = (HandlerEntry *)handlers->first; entry != (HandlerEntry *)handlers->last; entry++) {
        void *handler = entry->handler;
        if ((VCALL(handler, BUSTUP_IS_ACTIVE) & 0xff) != 0)
            return;
    }

    /* the transition lives inside the game state this screen is attached to */
    Transition *transition = (Transition *)(FIELD(uint32_t, self, 0xc) + 0x38c);
    SharedRef *slot = &transition->pictures[1];
    Surface *surface;

    if (slot->obj == NULL) {
        uint32_t created = CALL(Surface_MakeNew);
        VCALL(slot, 4);
        if (created != 0) {
            slot->obj = (void *)created;
            slot->prev = slot;
            slot->next = slot;
        }
        surface = (Surface *)slot->obj;
        VCALL(surface, SURFACE_CREATE_CLEARED, 800, 600, 0);
        ((Surface *)slot->obj)->keep_pixels = 1;
    }

    surface = (Surface *)slot->obj;
    VCALL(surface, SURFACE_DRAW, frame, 0, 0, 0, 0, 0);

    CALL(Transition_Start, (Transition *)(FIELD(uint32_t, self, 0xc) + 0x38c), 0x4b, 0x10, 0, 0x100);

    void *object = *(void **)((uint8_t *)self + 4);
    VCALL(object, 0, BustUpScreen_NextScene);
}

GAME_EMPTY_INIT(0x4182a0, CardView_StaticInit)
