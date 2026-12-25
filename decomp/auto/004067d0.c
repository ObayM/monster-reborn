#include "../types/anim.h"
#include "../cards.h"
#include "../types/duel_field.h"

typedef struct {
    uint8_t unknown_00[0x10];
    uint32_t from_place;        /* 0x10  step 3 puts the spot moved to here */
    uint32_t from_index;        /* 0x14  and the spot moved from here */
    uint32_t player;            /* 0x18 */
    uint32_t face_up;           /* 0x1c */
    uint32_t defense;           /* 0x20 */
    uint32_t card;              /* 0x24 */
    uint32_t zone;              /* 0x28 */
    SharedRef ref;              /* 0x2c */
} SummonFrame;

/* Special-summons a monster from the hand, or from a pile in newer card databases, and puts it on the field. */
GAME_FN(0x4067d0, CDECLCALL, void, Command_SummonFromHand, (void)) {
    SummonFrame *frame = (SummonFrame *)guest_frame();

    uint16_t where = Event_Arg1;
    uint32_t current = Event_Current;
    uint16_t card_high = Event_Arg3;
    uint32_t card_low = Event_Arg2;

    uint8_t from = where;
    uint8_t how = where >> 8;
    frame->from_index = from >> 4;
    frame->from_place = from & 0xf;
    frame->zone = how >> 4;
    frame->defense = (how >> 1) & 1;
    frame->face_up = how & 1;
    uint32_t player = (current >> 15) & 1;
    frame->player = player;

    uint32_t card = (uint32_t)card_high << 16 | (card_low & 0xffff);
    frame->card = card;
    uint32_t found = CALL(Card_FromKind, card & 0xfff);
    frame->card = (card & 0xfffff000) | (found & 0xfff);
    uint32_t card_id = frame->card & 0xfff;

    uint32_t from_index, from_player;
    if ((int32_t)CALL(Duel_GetVersion) < 1000) {
        if (frame->from_place == PLACE_GRAVE) {
            from_player = frame->from_index;
            from_index = 1;
        } else {
            from_index = frame->from_index;
            from_player = frame->player;
        }
    } else {
        if (frame->from_place == PLACE_DECK || frame->from_place == PLACE_FUSION || frame->from_place == PLACE_GRAVE) {
            uint32_t source = frame->from_index;
            frame->from_index = 1;
            frame->player = source;
        }
        from_index = frame->from_index;
        from_player = frame->player;
    }

    uint32_t state = Command_State;
    uint32_t step = state & 0x7fu;
    if (step > 4)
        return;

    switch (step) {
    case 0:
        state ^= ((state + 1) ^ state) & 0x7f;
        Command_State = state;
        /* fall through */
    case 1: {
        DuelField *screen = DuelField_Instance;
        for (SharedRef *ref = (SharedRef *)screen->overlays.first; ref != (SharedRef *)screen->overlays.last; ref++) {
            if (VCALL(ref->obj, EFFECT_IS_BUSY) & 0xff)
                return;
        }

        uint32_t lying = (frame->defense & 1) | (frame->face_up & 1) << 1;
        uint32_t spot = lying << 8 | (uint8_t)frame->zone;
        *(uint16_t *)&frame->zone = spot << 6 | (player & 1);

        uint32_t effect = CALL(Mem_Alloc, 0x188);
        if (effect != 0)
            effect = CALL(SpSummonEffect_Construct, effect, card_id, &frame->zone);

        frame->ref.obj = NULL;
        frame->ref.vtbl = ADDR(EffectRef_Vtable);
        frame->ref.prev = NULL;
        frame->ref.next = NULL;
        CALL(SharedRef_Set, &frame->ref, effect);

        DuelField *now = DuelField_Instance;
        CALL(Vector_InsertEffectRef, &now->overlays, now->overlays.last, &frame->ref);
        CALL(SharedRef_DestructEffect, &frame->ref);

        VCALL(DuelField_Instance->card_panel, 0x24, card_id);

        uint32_t next = Command_State & 0xffffc07f;
        Command_State = next ^ (((next + 1) ^ next) & 0x7f);
        return;
    }
    case 2: {
        /* bits 7 to 13 count 8 calls */
        uint32_t counted = state ^ ((((state & ~0x7f) + 0x80) ^ state) & 0x3f80);
        Command_State = counted;
        if ((counted & 0x3f80) < 0x400)
            return;
        counted &= 0xffffc07f;
        Command_State = counted ^ (((counted + 1) ^ counted) & 0x7f);
        return;
    }
    case 3: {
        uint32_t source = (from_index & 0xff) | frame->face_up << 9;
        source = source << 5 | (frame->from_place & 0x1f);
        *(uint16_t *)&frame->from_index = source << 1 | (from_player & 1);

        uint32_t lying = (frame->defense & 1) | (frame->face_up & 1) << 1;
        uint32_t to = lying << 8 | (uint8_t)frame->zone;
        *(uint16_t *)&frame->from_place = to << 6 | (player & 1);

        CALL(CardAnim_MoveToPlace, card_id, &frame->from_index, &frame->from_place);
        uint32_t next = Command_State;
        Command_State = next ^ (((next + 1) ^ next) & 0x7f);
        return;
    }
    case 4: {
        DuelField *screen = DuelField_Instance;
        for (SharedRef *ref = (SharedRef *)screen->overlays.first; ref != (SharedRef *)screen->overlays.last; ref++) {
            if (VCALL(ref->obj, EFFECT_IS_BUSY) & 0xff)
                return;
        }
        CALL(Hand_CloseGaps, player);
        CALL(Place_PutMonster, player, frame->zone, &frame->card, frame->defense, frame->face_up, player);
        END_COMMAND();
        return;
    }
    }
    return;
}
