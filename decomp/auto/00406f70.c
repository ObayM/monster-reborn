#include "../cards.h"
#include "../types/std.h"

/* Shows the card the current event played: reacts to it, queues the effect that puts its picture on the
 * field, and ends the command once every shown effect says it is done. */
GAME_FN(0x406f70, CDECLCALL, uint32_t, Command_ShowPlayedCard, (void)) {
    uint32_t kind = (uint32_t)Event_Arg1;
    uint32_t player = PLAYER;
    uint32_t card = CALL(Card_FromKind, kind) & 0xffffu;
    uint32_t state = STEP;

    if (state == 0) {
        if (CALL(Card_IsMonster, card) != 0) {
            uint32_t known = CALL(Card_Kind, card) & 0xffffu;
            CALL(Reaction_OnCardPlayed, player, known, card);
        }

        uint32_t word = Command_State;
        word ^= (word + 1 ^ word) & 0x7f;   /* NEXT_STEP() */
        Command_State = word;
        return word;
    }

    if (state == 1) {
        /* the effects already showing a card: each is asked whether it is done, one still busy keeps the command */
        uint32_t fieldBase = (uint32_t)DuelField_Instance;
        uint32_t entry = *(uint32_t *)(fieldBase + 0x132c);
        uint32_t lastSlot = fieldBase + 0x1330;
        uint32_t last = *(uint32_t *)lastSlot;

        while (entry != last) {
            void *object = (void *)*(uint32_t *)(entry + 4);
            uint32_t done = CALL_THIS(*(uint32_t *)(*(uint32_t *)object + 4), object);
            if ((done & 0xffu) != 0)
                return done;
            last = *(uint32_t *)lastSlot;
            entry += 0x10;
        }

        uint32_t effect = 0;
        uint8_t *memory = (uint8_t *)CALL(Mem_Alloc, 0x134);
        if (memory != 0)
            effect = CALL(ShowCardEffect_Construct, memory, card);

        Vector *effects = &FIELD(Vector, DuelField_Instance, 0x1328);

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

        uint32_t pos = (uint32_t)effects->last;
        CALL(Vector_InsertEffectRef, effects, pos, (uint32_t)ref);

        ref->vtbl = ADDR(EffectRef_Vtable);
        CALL(SharedRef_Release, (void *)ref);

        uint32_t word = Command_State;
        word ^= (word + 1 ^ word) & 0x7f;   /* NEXT_STEP() */
        Command_State = word;
        return word;
    }

    if (state == 2) {
        uint32_t fieldBase = (uint32_t)DuelField_Instance;
        uint32_t entry = *(uint32_t *)(fieldBase + 0x132c);
        uint32_t lastSlot = fieldBase + 0x1330;
        uint32_t last = *(uint32_t *)lastSlot;

        while (entry != last) {
            void *object = (void *)*(uint32_t *)(entry + 4);
            uint32_t done = CALL_THIS(*(uint32_t *)(*(uint32_t *)object + 4), object);
            if ((done & 0xffu) != 0)
                return done;
            last = *(uint32_t *)lastSlot;
            entry += 0x10;
        }

        uint32_t word = Command_State & 0xffffbfffu;   /* END_COMMAND() */
        Command_State = word;
        return word;
    }

    return state - 2;
}
