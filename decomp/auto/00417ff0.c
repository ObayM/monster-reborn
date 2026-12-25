#include "../types/bust_up.h"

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
