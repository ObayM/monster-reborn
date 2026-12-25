#include "../cards.h"
#include "../types/std.h"

/* Equips a monster: builds the lasting effect tying the two cards together and links their places. */
GAME_FN(0x40a230, CDECLCALL, void, Command_LinkCard, (void)) {
    if (STEP == 0) {
        GO_TO_STEP(1);

        uint32_t player = Event_Arg1 & 1;
        uint32_t place = Event_Arg1 >> 8;
        Place *target = PLACE_OF(player, place);
        uint32_t card_id = target->card.id;
        uint16_t target_spot = (uint16_t)(player | (place & 0x1f) << 1 | target->face_up << 15);
        uint16_t from_spot = (uint16_t)((Event_Arg2 & 1) | (Event_Arg2 >> 7 & 0x3e));

        uint32_t effect = 0;
        uint32_t memory = CALL(Mem_Alloc, 0x20);
        if (memory != 0)
            effect = CALL(LinkEffect_Construct, memory, card_id, &from_spot, &target_spot);

        Vector *refs = (Vector *)((uint8_t *)DuelField_Instance + 0x1328);

        SharedRef ref;
        ref.obj = NULL;
        ref.vtbl = ADDR(EffectRef_Vtable);
        ref.prev = NULL;
        ref.next = NULL;
        CALL_THIS(EffectRef_Vtable[1], &ref);

        if (effect != 0) {
            ref.obj = (void *)effect;
            ref.prev = &ref;
            ref.next = &ref;
        }

        CALL(Vector_InsertEffectRef, refs, refs->last, &ref);
        CALL(SharedRef_DestructEffect, &ref);
        return;
    }

    Vector *refs = (Vector *)((uint8_t *)DuelField_Instance + 0x1328);
    SharedRef *entry = (SharedRef *)refs->first;
    SharedRef *end = (SharedRef *)refs->last;

    while (entry != end) {
        if (VCALL(entry->obj, 4) & 0xff)
            return;
        end = (SharedRef *)refs->last;
        entry++;
    }

    uint32_t spot = (uint16_t)Event_Arg2;
    uint32_t from = Event_Arg1;
    uint32_t link = ((uint32_t)end & 0xffff0000u) | Event_Arg3;
    CALL(Place_AddLink, spot, from, link);

    END_COMMAND();
}
