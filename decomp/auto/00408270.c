#include "../cards.h"
#include "../types/screen_effect.h"

/* the three fusion material cards fly together and the fused monster appears on the field;
 * every step first waits until none of the effects shown on the field is still busy */

/* the part of the duel screen this works with: the list of effects it is showing,
 * one SharedRef per effect */
typedef struct {
    uint8_t pad[0x1328];
    Vector shown;               /* 0x1328 */
} DuelFieldEffects;

/* the first effect on the field that is still busy showing something, or 0 when all are done */
static uint32_t BusyShownEffect(Vector *shown)
{
    for (SharedRef *ref = (SharedRef *)shown->first; (uint8_t *)ref != shown->last; ref++) {
        void *object = ref->obj;
        uint32_t busy = VCALL(object, 4);
        if ((uint8_t)busy != 0) return busy;
    }
    return 0;
}

GAME_FN(0x408270, CDECLCALL, uint32_t, Command_ShowThreeCards, (void)) {
    uint32_t player = PLAYER;
    uint32_t id = CALL(Card_FromKind, ARG(1)) & 0xffff;
    uint32_t step = STEP;

    /* step 0: announce the fusion */
    if (step == 0) {
        CALL(Reaction_PlayLine08, player, KIND(id));
        return NEXT_STEP();
    }

    DuelFieldEffects *screen = (DuelFieldEffects *)DuelField_Instance;

    if (step != 1) {
        uint32_t busy = BusyShownEffect(&screen->shown);
        if (busy != 0) return busy;
        return END_COMMAND();
    }

    /* step 1: create the fused monster's effect and hang it on the field */
    uint32_t busy = BusyShownEffect(&screen->shown);
    if (busy != 0) return busy;

    uint32_t memory = CALL(Mem_Alloc, 0xc4);
    FusionEffect *effect = NULL;
    if (memory != 0)
        effect = (FusionEffect *)CALL(FusionEffect_Construct, memory, player, id,
                                      Event_CardId0, Event_CardId1, Event_CardId2);

    screen = (DuelFieldEffects *)DuelField_Instance;

    SharedRef ref;
    ref.obj = NULL;
    ref.vtbl = ADDR(EffectRef_Vtable);
    ref.prev = NULL;
    ref.next = NULL;
    CALL_FAST(EffectRef_Vtable[1], &ref, screen);

    if (effect != NULL) {
        ref.obj = effect;
        ref.prev = &ref;
        ref.next = &ref;
    }

    uint8_t *end = screen->shown.last;
    CALL(Vector_InsertEffectRef, &screen->shown, end, &ref);

    ref.vtbl = ADDR(EffectRef_Vtable);
    CALL(SharedRef_Release, &ref);

    return NEXT_STEP();
}
