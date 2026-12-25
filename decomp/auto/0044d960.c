#include "../types/duel.h"
#include "../types/duel_field.h"
#include "../types/tutorial.h"

/* brings up the duel screen: input, the mode's helper objects and the pile displays */
GAME_FN(0x44d960, THISCALL, uint32_t, DuelField_Init, (uint8_t *self)) {
    uint8_t *frame = (uint8_t *)guest_frame();

    CALL(KeyBindings_IgnoreUntilUpdate, FIELD(uint8_t *, self, 0x0c) + 0x410);

    uint8_t *owner = FIELD(uint8_t *, self, 0x0c);
    VCALL(owner + 0x248, 0x18);

    DuelField_Instance = (DuelField *)self;
    FIELD(uint32_t, self, 0x1314) = 1;
    Match_Result = 0;

    owner = FIELD(uint8_t *, self, 0x0c);
    FIELD(uint32_t, self, 0x1320) = 0;
    FIELD(uint8_t *, self, 0x34) = owner + 0x38c;

    if (Duel_Mode == 6) {
        SharedRef *tutorial_ref = (SharedRef *)(self + 0x1338);
        VCALL(tutorial_ref, 4);

        uint32_t tutorial = 0;
        uint32_t alloc = CALL(Mem_Alloc, 0x238);
        FIELD(uint32_t, frame, 0x10) = alloc;
        if (alloc)
            tutorial = CALL(Tutorial_Construct, (uint8_t *)alloc);

        tutorial_ref->obj = (void *)tutorial;
        tutorial_ref->prev = tutorial_ref;
        tutorial_ref->next = tutorial_ref;
    }

    if (Duel_Mode == MODE_NETWORK) {
        uint32_t chat = 0;
        uint32_t alloc = CALL(Mem_Alloc, 0x1c0);
        FIELD(uint32_t, frame, 0x10) = alloc;
        if (alloc)
            chat = CALL(Chat_Construct, (Chat *)alloc);

        SharedRef *ref = (SharedRef *)(frame + 0x14);
        ref->obj = NULL;
        ref->vtbl = ADDR(EffectRef_Vtable);
        ref->prev = NULL;
        ref->next = NULL;

        CALL_THIS(EffectRef_Vtable[1], ref);

        if (chat) {
            ref->obj = (void *)chat;
            ref->prev = ref;
            ref->next = ref;
        }

        Vector *chat_refs = (Vector *)(self + 0x1328);
        CALL(Vector_InsertEffectRefs, chat_refs, chat_refs->last, 1, ref);

        ref->vtbl = ADDR(EffectRef_Vtable);
        CALL(SharedRef_Release, ref);
        ref->vtbl = ADDR(BaseRef_Vtable);
    }

    /* rewinds the hand position lists: each end goes back to its start */
    uint32_t old_hand_last = GAME_VAR(uint32_t, ADDR(Hand_PositionsLast));
    uint32_t old_hand_first = GAME_VAR(uint32_t, ADDR(Hand_PositionsFirst));
    GAME_VAR(uint32_t, ADDR(Hand_CardCount)) = 0;
    GAME_VAR(uint32_t, 0x5f32cc) = 0;
    FIELD(uint32_t, frame, 0x10) = old_hand_last;

    uint32_t old_hand_end = GAME_VAR(uint32_t, 0x5f32c0);
    GAME_VAR(uint32_t, ADDR(Hand_PositionsLast)) = old_hand_first;
    uint32_t old_hand_start = GAME_VAR(uint32_t, 0x5f32bc);
    GAME_VAR(uint32_t, 0x5f32c0) = old_hand_start;
    FIELD(uint32_t, frame, 0x10) = old_hand_end;

    GAME_VAR(uint32_t, 0x5f32dc) = 0;
    GAME_VAR(uint32_t, ADDR(Pile_DeckThickness)) = 0;
    GAME_VAR(uint32_t, 0x5f32e4) = 0;
    GAME_VAR(uint32_t, ADDR(Pile_GraveThickness)) = 0;
    GAME_VAR(uint32_t, 0x5f32ec) = 0;
    GAME_VAR(uint32_t, ADDR(Pile_FusionThickness)) = 0;

    CALL(CardViews_SyncPiles, self + 0x47c);
    return CALL_THIS(AT_DuelField_PlayMusic, self);
}
