#include "../types/anim.h"
#include "../cards.h"
#include "../types/duel_field.h"

/* shows the summoning of the card with number Event_Arg1: waits for the effects on the duel field, puts a summon
 * effect there and waits for that one too */
GAME_FN(0x4061b0, CDECLCALL, void, Command_ShowSummonEffect, (void)) {
    uint8_t *frame = (uint8_t *)guest_frame();
    uint32_t kind = Event_Arg1;
    uint32_t player = (Event_Current & 0xffff) >> 15;
    uint32_t id = CALL(Card_FromKind, kind) & 0xffff;
    uint32_t state = STEP;
    uint32_t place = Event_Arg2 & 0xffff;
    uint32_t how = Event_Arg3;
    uint32_t out = (uint32_t)(uintptr_t)(frame + 0x16);
    uint32_t spot = (uint32_t)(uintptr_t)(frame + 0x10);
    SharedRef *shared = (SharedRef *)(frame + 0x1c);
    uint32_t effect, view, returned;

    *(volatile uint32_t *)(frame + 0x18) = id;

    if (state == 0) {
        NEXT_STEP();
    } else if (state != 1) {
        if (state != 2) return;
        DuelField *screen = DuelField_Instance;
        for (SharedRef *ref = (SharedRef *)screen->overlays.first; ref != (SharedRef *)screen->overlays.last; ref++) {
            if ((uint8_t)VCALL(ref->obj, EFFECT_IS_BUSY)) return;
        }
        END_COMMAND();
        return;
    }

    DuelField *field = DuelField_Instance;
    SharedRef *entry = (SharedRef *)field->overlays.first;
    *(volatile uint32_t *)(frame + 0x10) = (uint32_t)(uintptr_t)&field->overlays.last;
    for (; entry != (SharedRef *)field->overlays.last; entry++) {
        if ((uint8_t)VCALL(entry->obj, EFFECT_IS_BUSY)) return;
    }

    view = CALL(CardViews_Get, player, place, 0);
    returned = CALL(CardView_GetSpot, view, out);
    *(volatile uint16_t *)(frame + 0x10) = *(volatile uint16_t *)(uintptr_t)returned;

    if (how == 2) {
        effect = CALL(Mem_Alloc, 0x188);
        if (effect) effect = CALL(SpSummonEffect_Construct, effect, id, spot);
        Vector *overlays = &DuelField_Instance->overlays;
        CALL(SharedRef_InitEffect, shared, 0, 0);
        CALL(SharedRef_Set, shared, effect);
        CALL(Vector_InsertEffectRef, overlays, overlays->last, shared);
        *(volatile uint32_t *)(frame + 0x1c) = ADDR(EffectRef_Vtable);
        CALL(SharedRef_Release, shared);
    } else {
        effect = CALL(Mem_Alloc, 0xb4);
        if (effect) effect = CALL(SummonEffect_Construct, effect, id, spot);
        Vector *overlays = &DuelField_Instance->overlays;
        CALL(SharedRef_InitEffect, shared, 0, 0);
        VCALL(shared, 4);
        if (effect != 0) {
            *(volatile uint32_t *)(frame + 0x20) = effect;
            *(volatile uint32_t *)(frame + 0x28) = (uint32_t)(uintptr_t)shared;
            *(volatile uint32_t *)(frame + 0x24) = (uint32_t)(uintptr_t)shared;
        }
        CALL(Vector_InsertEffectRef, overlays, overlays->last, shared);
        CALL(SharedRef_DestructEffect, shared);
    }

    VCALL(DuelField_Instance->card_panel, 0x24, id);
    NEXT_STEP();
}
