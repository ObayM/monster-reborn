/* Animated commands: attacks, place marks, flipping */
#include "../types/anim.h"
#include "../cards.h"
#include "../types/duel_field.h"

/* has the attack display go back to waiting, then ends the command */
GAME_FN(0x407860, CDECLCALL, void, Command_ClearAttackDisplay, (void)) {
    CALL_CDECL(AT_AttackDisplay_ClearPick, (uint32_t)Event_Arg1);
    END_COMMAND();
}

/* puts attacker, target and their players on the attack display, then waits until it is done */
GAME_FN(0x407880, CDECLCALL, uint32_t, Command_DeclareAttack, (void)) {
    uint32_t player = (Event_Current & 0xffffu) >> 15;
    uint32_t attacker_place = Event_Arg1;
    uint32_t target_place = Event_Arg2 & 0xffffu;
    uint32_t target_player = Event_Arg3;

    if ((GAME_VAR(uint8_t, ADDR(Command_State)) & 0x7f) == 0) {
        GAME_VAR(uint16_t, ADDR(Battle_State)) &= 0xfffb;
        uint32_t flip = (GAME_VAR(uint8_t, ADDR(Battle_State)) ^ player) & 1u;
        GAME_VAR(uint16_t, ADDR(Battle_State)) ^= (uint16_t)flip;

        /* bit 1: who is attacked, 8 to 10: the attacker's place, 11 to 13: the target's */
        uint32_t side = (target_player != 0 ? target_player - 1u : 1u - player) & 1u;
        uint32_t bits = ((target_place & 7u) << 3) | (attacker_place & 7u);
        bits = (bits << 7) | side;
        bits = (bits << 1) | (Battle_State & 0xc0fdu);
        GAME_VAR(uint16_t, ADDR(Battle_State)) = (uint16_t)bits;

        CALL(AttackDisplay_SetAttacker, attacker_place);
        CALL(AttackDisplay_SetTarget, target_player - 1u, target_place);

        /* bump the 7-bit step counter */
        uint32_t state = Command_State;
        Command_State = state ^ (((state + 1) ^ state) & 0x7f);
    }

    uint32_t playing = CALL(AttackDisplay_IsPlaying);
    if (playing != 0) {
        return playing;
    }
    END_COMMAND();
    return Command_State;
}

/* puts a direct attack, the monster against the player, on the attack display */
GAME_FN(0x407960, CDECLCALL, void, Command_DeclareDirectAttack, (void)) {
    uint32_t player = (Event_Current & 0xffffu) >> 15;
    uint32_t attacker_place = Event_Arg1;
    if ((GAME_VAR(uint8_t, ADDR(Command_State)) & 0x7f) == 0) {
        GAME_VAR(uint8_t, ADDR(Battle_State)) |= 4u;
        uint32_t flip = (GAME_VAR(uint8_t, ADDR(Battle_State)) ^ player) & 1u;
        GAME_VAR(uint16_t, ADDR(Battle_State)) ^= (uint16_t)flip;

        /* bit 3: direct attack, 5: against the player, bit 1 the other player, 8 to 10 the attacker's place */
        uint32_t other_side = ((uint32_t)(int32_t)((int8_t)(player + 1) * (int8_t)0xfe)) & 2u;
        uint32_t kept = Battle_State & 0xe8fdu;
        uint32_t place_bits = ((attacker_place & 7u) | 0x28u) << 8;
        GAME_VAR(uint16_t, ADDR(Battle_State)) = (uint16_t)((other_side ^ kept) | place_bits);

        CALL(AttackDisplay_SetAttacker, attacker_place);
        CALL(AttackDisplay_SetTarget, 1 - player, 0xffffffffu);

        /* bump the 7-bit step counter */
        uint32_t state = Command_State;
        Command_State = state ^ (((state + 1) ^ state) & 0x7f);
    }
    if (CALL(AttackDisplay_IsPlaying) == 0) {
        END_COMMAND();
    }
}

/* has the attack display show the outcome of the fight and the damage both sides took */
GAME_FN(0x407a20, CDECLCALL, void, Command_ShowBattleDamage, (void)) {
    uint32_t damage_player0 = Event_Arg3 & 0xffu;
    uint32_t damage_player1 = Event_Arg3 >> 8u;
    uint32_t left = Fighter_Damage;
    uint32_t right = Battle_DamageRight;
    if ((GAME_VAR(uint8_t, ADDR(Command_State)) & 0x7f) == 0) {
        CALL(Battle_CalcResult, 0);
        CALL(AttackDisplay_ShowResult, left, right, damage_player0, damage_player1);
        /* bump the 7-bit step counter */
        uint32_t state = Command_State;
        Command_State = state ^ (((state + 1) ^ state) & 0x7f);
    }
    if (CALL(AttackDisplay_IsPlaying) == 0) {
        END_COMMAND();
    }
}

/* marks the place held back as a tribute for the card now being played */
GAME_FN(0x407a90, CDECLCALL, void, Command_AddPlaceMark, (void)) {
    uint32_t player = (Event_Current & 0xffffu) >> 15;
    CALL(PlaceMarks_AddHeldTribute, player, Event_Arg1);
    END_COMMAND();
}

/* shows the tribute mark for the event's place and moves on once the animation is done */
GAME_FN(0x407ac0, CDECLCALL, uint32_t, Command_ShowPlaceMark, (void)) {
    if (STEP == 0) {
        CALL(PlaceMarks_ShowTribute, PLAYER, (Event_Arg2 & 0xffff) + Event_Arg1);
        NEXT_STEP();
    }
    uint32_t busy = CALL(PlaceMarks_IsBusy);
    if (busy == 0) return END_COMMAND();
    return busy;
}

/* adds the fusion summon mark for the event's player and place */
GAME_FN(0x407b30, CDECLCALL, uint32_t, Command_ShowFusionMark, (void)) {
    CALL(PlaceMarks_AddFusion, PLAYER, Event_Arg1, Event_Arg2 & 0xffff);
    return END_COMMAND();
}

/* releases the mark on the event's place and moves on once the animation is done */
GAME_FN(0x407b70, CDECLCALL, uint32_t, Command_UpdatePlaceMark, (void)) {
    if (STEP == 0) {
        CALL(PlaceMarks_Release, PLAYER, Event_Arg1, Event_Arg2 & 0xffff);
        NEXT_STEP();
    }
    uint32_t busy = CALL(PlaceMarks_IsBusy);
    if (busy == 0) return END_COMMAND();
    return busy;
}

/* per-frame tick: periodically calls Reaction_OnCardResult, then polls the objects in the list at +0x132c until one returns nonzero */
GAME_FN(0x407be0, CDECLCALL, void, Command_ReactToCardResult, (void)) {
    if (STEP == 0) {
        uint32_t current_event = Event_Current;
        uint32_t arg1 = Event_Arg1;
        uint32_t arg3 = Event_Arg3;
        CALL(Reaction_OnCardResult, (uint16_t)current_event >> 15, arg1, arg3);
        uint32_t state = Command_State;
        state ^= ((state + 1) ^ state) & 0x7f;
        Command_State = state;
    }
    Vector *list = &FIELD(Vector, DuelField_Instance, 0x1328);
    SharedRef *entry = (SharedRef *)list->first;
    if (entry != (SharedRef *)list->last) {
        do {
            void *object = entry->obj;
            if ((VCALL(object, 4) & 0xff) != 0)
                return;
            entry++;
        } while (entry != (SharedRef *)list->last);
    }
    CALL(DuelField_UpdateMusic);
    END_COMMAND();
}

/* Turns a card on the table over: sound and animation first, its flags change once they are done */
GAME_FN(0x407c70, CDECLCALL, void, Command_FlipCard, (void)) {
    uint32_t current = Event_Current;   /* low half: whose event it is, high half: the place */
    uint32_t rest = Event_Arg2;         /* low half: 1 to turn it over, high half: 1 to show it */
    uint32_t player = (current >> 15) & 1;
    uint32_t place = current >> 16;
    uint32_t turn_over = rest & 0xffff;
    uint32_t show = rest >> 16;
    Place *card = PLACE_OF(player, place);

    if (card->card.id == 0) {
        END_COMMAND();
        return;
    }

    uint32_t state = Command_State;

    switch (state & 0x7f) {
    case 0:
        if (show != 0 && turn_over == 0) {
            uint8_t flags = FIELD(uint8_t, card, 6);
            CALL(Sound_CreateEventObject, player, 1 - (flags & 1));
            state = Command_State;
        }
        Command_State = state ^ (((state + 1) ^ state) & 0x7f);
        return;

    case 1: {
        /* wait until every animation on the duel screen has finished */
        uint8_t *field = (uint8_t *)DuelField_Instance;
        uint32_t entry = FIELD(uint32_t, field, 0x132c);
        while (entry != FIELD(uint32_t, field, 0x1330)) {
            void *animation = FIELD(void *, entry, 4);
            if ((VCALL(animation, 4) & 0xff) != 0) return;
            entry += 0x10;
        }

        uint8_t flags = FIELD(uint8_t, card, 6);
        uint32_t face_up = ((flags >> 1) & 1) ^ (turn_over & 0xff);
        uint32_t flip = (face_up << 24) | ((1 - (flags & 1)) << 16) | ((place & 0xff) << 8) | (player & 0xff);
        CALL(CardAnim_Start, 1, flip);
        if (show != 0 && turn_over != 0) {
            CALL(Place_SetFlag, player, place, 1, 1);
        }
        state = Command_State;
        Command_State = state ^ (((state + 1) ^ state) & 0x7f);
        return;
    }

    case 2: {
        uint16_t flags = card->flags;
        flags = (flags & 0xfffc) | ((flags & 1) ^ 1) | ((((flags >> 1) & 1) ^ (turn_over & 1)) << 1);
        card->flags = flags;
        if ((flags & 2) == 0 && turn_over != 0) {
            CALL(Monster_ResetFaceDown, player, place);
        }
        END_COMMAND();
        return;
    }
    }
}

/* Changing a monster's position: first the cue, then the flip animation, then the card itself is turned over */
GAME_FN(0x407e60, CDECLCALL, uint32_t, Command_ChangePosition, (void)) {
    uint32_t player = (Event_Current & 0xffffu) >> 15;  /* whose place it is: the first argument's top bit */
    uint32_t place = (uint32_t)Event_Arg1;
    uint32_t options = (uint32_t)Event_Arg3;            /* bit 0: play the seat cue, bit 1: set the place's flag */
    uint32_t play_cue = options & 1u;
    uint32_t set_flag = options & 2u;
    /* the top byte of the second argument: the new facing comes with the event */
    uint32_t face_up_given = (uint32_t)GAME_VAR(uint8_t, 0xa550a7);
    uint32_t face_up_arg = Event_Arg2 & 0xffu;          /* its low byte: the facing to show */
    uint8_t *slot = (uint8_t *)(ADDR(Place_Card) + place * 0x90u + player * SIDE);

    if (ID(slot) == 0)
        return END_COMMAND();

    uint32_t step = Command_State & 0x7fu;

    if (step == 0) {
        if (play_cue != 0) {
            CALL(Duel_PlaySeatCue, player);
        }
        uint32_t state = Command_State;
        uint32_t next = state ^ (((state + 1u) ^ state) & 0x7fu);   /* on to the next step */
        Command_State = next;
        return next;
    }

    if (step == 1) {
        uint8_t flags_byte = FIELD(uint8_t, slot, 6);   /* bit 0: it lies in defense, bit 1: face up */
        uint32_t face_up;
        if (face_up_given != 0) {
            face_up = face_up_arg;
        } else {
            face_up = 1u - (((uint32_t)flags_byte >> 1) & 1u);  /* the other way up than it lies now */
        }
        uint32_t payload = player
                         | ((place & 0xffu) << 8)
                         | (((uint32_t)flags_byte & 1u) << 16)
                         | (face_up << 24);
        CALL(CardAnim_Start, 2u, payload);
        if (set_flag != 0) {
            CALL(Place_SetFlag, player, place, 1u, 1u);
        }
        uint32_t state = Command_State;
        uint32_t next = state ^ (((state + 1u) ^ state) & 0x7fu);
        Command_State = next;
        return next;
    }

    if (step == 2) {
        if (face_up_given != 0)
            return END_COMMAND();

        uint16_t flags = FIELD(uint16_t, slot, 6);
        flags ^= 2u;
        FIELD(uint16_t, slot, 6) = flags;

        if ((flags & 2u) != 0) {
            uint16_t stamp = Place_NextStamp;
            FIELD(uint16_t, slot, 4) = stamp;
            Place_NextStamp = (uint16_t)(stamp + 1u);
        } else {
            CALL(Monster_ResetFaceDown, player, place);
        }

        return END_COMMAND();
    }

    return step - 2u;
}

/* bumps the 7 bit step counter */
static void StepOn(void)
{
    uint32_t state = Command_State;

    Command_State = state ^ (((state + 1) ^ state) & 0x7f);
}

/* Activates the card in the picked field slot, one step of the command per run. */
GAME_FN(0x408030, CDECLCALL, void, Command_ActivateOnField, (void)) {
    uint32_t current = Event_Current;
    uint32_t player = ((current & 0xffff) >> 15) & 1;
    uint32_t slot = Event_Arg1;
    Place *place = (Place *)(ADDR(Place_Card) + slot * 0x90 + player * 0xd44);
    uint32_t state = Command_State;
    uint32_t id = place->card.id;

    if (id == 0) {
        Command_State = state & 0xffffbfff;
        return;
    }

    uint32_t step = state & 0x7f;
    if (step > 3)
        return;

    if (step == 0) {
        uint32_t kind = CALL(Card_Kind, id) & 0xffff;
        CALL(Reaction_OnCardActivated, player, kind);
        StepOn();
        return;
    }

    if (step == 1) {
        /* every effect on the duel field may hold the command back for a while */
        DuelField *screen = DuelField_Instance;
        for (SharedRef *ref = (SharedRef *)screen->overlays.first; ref != (SharedRef *)screen->overlays.last; ref++) {
            if (VCALL(ref->obj, EFFECT_IS_BUSY) & 0xff)
                return;
        }

        /* a set card is turned over, the flip is shown unless it was already face up */
        uint8_t flags = *(uint8_t *)&place->flags;
        if (!(flags & 2)) {
            uint32_t slot_low = slot & 0xff;
            uint32_t anim = (player & 0xff) | slot_low << 8 | (flags & 1) << 16 | (1 - (flags >> 1 & 1)) << 24;

            CALL_THIS(AT_CardAnim_Start, slot_low << 8, 2, anim);
        }
        StepOn();
        return;
    }

    if (step == 2) {
        place->face_up = 1;

        uint16_t stamp = Place_NextStamp;
        place->stamp = stamp;
        Place_NextStamp = stamp + 1;

        CALL(Place_SetFlag, player, slot, PLACE_FLAG_IN_USE, 1);
        uint32_t kind = CALL(Card_Kind, id) & 0xffff;
        CALL(Reaction_OnCardPlayed, player, kind);
        StepOn();
        return;
    }

    DuelField *screen = DuelField_Instance;
    for (SharedRef *ref = (SharedRef *)screen->overlays.first; ref != (SharedRef *)screen->overlays.last; ref++) {
        if (VCALL(ref->obj, EFFECT_IS_BUSY) & 0xff)
            return;
    }
    END_COMMAND();
}

/* Looks up the three cards the event names, stores their ids and ends the command */
GAME_FN(0x408210, CDECLCALL, uint32_t, Command_StoreCardIds, (void)) {
    Event_CardId0 = CALL(Card_FromKind, Event_Arg1) & 0xffffu;
    Event_CardId1 = CALL(Card_FromKind, GAME_VAR(uint16_t, ADDR(Event_Arg2))) & 0xffffu;
    Event_CardId2 = CALL(Card_FromKind, Event_Arg3) & 0xffffu;

    Command_State &= 0xffffbfffu;
    return Command_State;
}
