#include "../types/anim.h"
#include "../cards.h"
#include "../types/duel_field.h"

/* bumps the 7 bit step counter */
static uint32_t StepOn(void)
{
    uint32_t state = Command_State;

    state ^= ((state + 1) ^ state) & 0x7f;
    Command_State = state;
    return state;
}

/* Shows the card the current event played: reacts to it, queues the effect that puts its picture on the
 * field, and ends the command once every shown effect says it is done. */
GAME_FN(0x406f70, CDECLCALL, uint32_t, Command_ShowPlayedCard, (void)) {
    uint32_t kind = Event_Arg1;
    uint32_t player = PLAYER;
    uint32_t card = CALL(Card_FromKind, kind) & 0xffff;
    uint32_t state = STEP;

    if (state == 0) {
        if (CALL(Card_IsMonster, card) != 0) {
            uint32_t known = CALL(Card_Kind, card) & 0xffff;
            CALL(Reaction_OnCardPlayed, player, known, card);
        }
        return StepOn();
    }

    if (state == 1) {
        /* the effects already showing a card: each is asked whether it is done, one still busy keeps the command */
        DuelField *screen = DuelField_Instance;
        for (SharedRef *ref = (SharedRef *)screen->overlays.first; ref != (SharedRef *)screen->overlays.last; ref++) {
            uint32_t busy = VCALL(ref->obj, EFFECT_IS_BUSY);
            if (busy & 0xff)
                return busy;
        }

        uint32_t effect = CALL(Mem_Alloc, 0x134);
        if (effect != 0)
            effect = CALL(ShowCardEffect_Construct, effect, card);

        Vector *effects = &DuelField_Instance->overlays;

        /* a shared reference to the new effect, on the guest stack so the vector can copy it in */
        volatile SharedRef *ref = (volatile SharedRef *)((uint8_t *)guest_frame() + 0xc);
        ref->obj = NULL;
        ref->vtbl = ADDR(EffectRef_Vtable);
        ref->prev = NULL;
        ref->next = NULL;
        CALL_THIS(EffectRef_Vtable[1], ref);

        if (effect != 0) {
            ref->obj = (void *)effect;
            ref->prev = (SharedRef *)ref;
            ref->next = (SharedRef *)ref;
        }

        uint8_t *pos = effects->last;
        CALL(Vector_InsertEffectRef, effects, pos, ref);

        ref->vtbl = ADDR(EffectRef_Vtable);
        CALL(SharedRef_Release, ref);

        return StepOn();
    }

    if (state == 2) {
        DuelField *screen = DuelField_Instance;
        for (SharedRef *ref = (SharedRef *)screen->overlays.first; ref != (SharedRef *)screen->overlays.last; ref++) {
            uint32_t busy = VCALL(ref->obj, EFFECT_IS_BUSY);
            if (busy & 0xff)
                return busy;
        }

        return END_COMMAND();
    }

    return state - 2;
}
