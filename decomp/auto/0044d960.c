#include "../types/duel.h"
#include "../types/duel_field.h"
#include "../types/game.h"

/* brings up the duel screen: input, the mode's helper objects and the pile displays */
GAME_FN(0x44d960, THISCALL, uint32_t, DuelField_Init, (DuelField *self)) {
    uint8_t *frame = (uint8_t *)guest_frame();

    CALL(KeyBindings_IgnoreUntilUpdate, ((Game *)self->game)->keys);
    VCALL(&((Game *)self->game)->mouse, 0x18);

    DuelField_Instance = self;
    self->draw_mask = 1;
    Match_Result = 0;

    Game *game = (Game *)self->game;
    self->hover_frames = 0;
    FIELD(Stage *, self, 0x34) = &game->stage;

    if (Duel_Mode == 6) {
        SharedRef *ref = &self->tutorial;
        VCALL(ref, 4);

        uint32_t tutorial = 0;
        uint32_t memory = CALL(Mem_Alloc, 0x238);
        FIELD(uint32_t, frame, 0x10) = memory;
        if (memory)
            tutorial = CALL(Tutorial_Construct, memory);

        ref->obj = (void *)tutorial;
        ref->prev = ref;
        ref->next = ref;
    }

    if (Duel_Mode == MODE_NETWORK) {
        uint32_t chat = 0;
        uint32_t memory = CALL(Mem_Alloc, 0x1c0);
        FIELD(uint32_t, frame, 0x10) = memory;
        if (memory)
            chat = CALL(Chat_Construct, memory);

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

        CALL(Vector_InsertEffectRefs, &self->overlays, self->overlays.last, 1, ref);

        ref->vtbl = ADDR(EffectRef_Vtable);
        CALL(SharedRef_Release, ref);
        ref->vtbl = ADDR(BaseRef_Vtable);
    }

    /* empties the hand: the position lists go back to their starts, the piles get no thickness */
    uint32_t old_last = Hand_PositionsLast[0];
    uint32_t first = Hand_PositionsFirst[0];
    Hand_CardCount[0] = 0;
    Hand_CardCount[1] = 0;
    FIELD(uint32_t, frame, 0x10) = old_last;

    uint32_t old_end = Hand_PositionsEnd;
    Hand_PositionsLast[0] = first;
    uint32_t start = Hand_PositionsStart;
    Hand_PositionsEnd = start;
    FIELD(uint32_t, frame, 0x10) = old_end;

    Pile_DeckThickness[1] = 0;
    Pile_DeckThickness[0] = 0;
    Pile_GraveThickness[1] = 0;
    Pile_GraveThickness[0] = 0;
    Pile_FusionThickness[1] = 0;
    Pile_FusionThickness[0] = 0;

    CALL(CardViews_SyncPiles, &self->cards);
    return CALL_THIS(AT_DuelField_PlayMusic, self);
}
