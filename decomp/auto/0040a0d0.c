#include "../cards.h"
#include "../types/std.h"

/* The "show a card list" command: at step 0 it builds the link effect named by the two
 * spots in the arguments and hangs it on the duel field, then it waits while anything
 * in that list is busy, adds the link and ends the command. */
GAME_FN(0x40a0d0, CDECLCALL, uint32_t, Command_ShowCardList, (void)) {
    uint32_t card = CALL(Card_FromKind, Event_Arg3) & 0xffff;

    if (STATE & 0x7f) {
        Vector *refs = (Vector *)((uint8_t *)DuelField_Instance + 0x1328);
        SharedRef *ref = (SharedRef *)refs->first;
        SharedRef *end = (SharedRef *)refs->last;
        while (ref != end) {
            uint32_t busy = VCALL(ref->obj, 4);
            if (busy & 0xff)
                return busy;
            end = (SharedRef *)refs->last;
            ++ref;
        }
        CALL(Place_AddLink, GAME_VAR(uint16_t, ADDR(Event_Arg2)), Event_Arg1, 1);
        return END_COMMAND();
    }

    NEXT_STEP();

    /* the arguments are TABLE_SPOTs; turn them into the player | place << 1 form a link takes */
    uint32_t from_spot = Event_Arg1;
    uint32_t to_spot = Event_Arg2;
    from_spot = (from_spot & 1) | ((from_spot >> 7) & 0x3e);
    to_spot = (to_spot & 1) | ((to_spot >> 7) & 0x3e);

    void *obj = (void *)CALL(Mem_Alloc, 0x20);
    uint32_t effect = obj ? CALL(LinkEffect_Construct, obj, card, &to_spot, &from_spot) : 0;

    Vector *refs = (Vector *)((uint8_t *)DuelField_Instance + 0x1328);

    SharedRef ref;
    ref.obj = NULL;
    ref.vtbl = ADDR(EffectRef_Vtable);
    ref.next = NULL;
    ref.prev = NULL;
    CALL_THIS(EffectRef_Vtable[1], &ref);
    if (effect) {
        ref.obj = (void *)effect;
        ref.prev = &ref;
        ref.next = &ref;
    }
    CALL(Vector_InsertEffectRef, refs, (uint32_t)refs->last, &ref);
    return CALL(SharedRef_DestructEffect, &ref);
}
