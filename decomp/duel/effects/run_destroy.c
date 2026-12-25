/* Effects that destroy monsters and other cards on the table */
#include "../../cards.h"
#include "../../types/cursor.h"

/* Time Wizard: call a coin toss. Right destroys the other side's monsters, wrong your own, and costs half their attack */
#define OWN(card) (EFFECT_AT(card) << 15)
#define PICKED_PLAYER Cursor_Player
#define PICKED_PLACE (Cursor_Place + Cursor_Index)

GAME_FN(0x5835f0, CDECLCALL, uint16_t, Run_TimeWizard, (uint8_t *effect))
{
    if (effect[4] & 4) return 0;
    char with[0x100], line[0x100];
    uint32_t id, extra;   /* the owner is read anew each time, calls may change it */
    switch (Ask_RunStep) {
    case 0x80:
        send_message(OWN(effect) | 0x94, EFFECT_AT(effect) >> 1 & 0x1f, 0, 0);
        if (COMPUTER(OWNER(effect))) ANSWER = CALL(Rand_Range, 2);
        else { SHOW(0x38); YES_OR_NO(7, 0); }
        return 0x7f;
    case 0x7f: {
        uint32_t thrown = CALL(Rand_Range, 2), total = 0;
        CALL(Event_Post, (uint16_t)(OWN(effect) | 0xe0), ANSWER, thrown, EFFECT_AT(effect) >> 1 & 0x1f);
        if (thrown == ANSWER) {
            CALL(Field_DestroyBy, effect, 0x1f << (16 - OWNER(effect) * 16));
            if ((int)CALL(Field_CountFreeZones, OWNER(effect)) <= 0 || (int)CALL(Selection_Build, OWNER(effect), 0xf, 0) <= 0
                || !CALL(Player_CanSpecialSummon, OWNER(effect)) || CALL(Field_CountActiveBoth, 0x58a))
                return 10;
            return CALL(Field_CountActive, OWNER(effect), 0x22) || CALL(Field_CountActive, OWNER(effect), 0x4ba)
                || CALL(Field_CountActive, OWNER(effect), 0x7f2) ? 0x78 : 10;
        }
        for (uint32_t i = 0; i < 5; i++)
            if (ID(PLACE(OWNER(effect), i)))
                total += CALL(Monster_Attack, OWNER(effect), i);
        CALL(Field_DestroyBy, effect, 0x1f << OWNER(effect) * 16);
        total = CALL(Half_RoundDown, total);
        CALL(Player_TakeDamage, OWNER(effect), total);
        return 10;
    }
    case 0x78:
        if (COMPUTER(OWNER(effect))) { ANSWER = 0; return 0x77; }
        id = CALL(Card_FromKind, 0x22);
        CALL(Format_ExpandString, with, 0x39, CALL(Card_Name, id));
        id = CALL(Card_FromKind, 0x4b2);
        CALL(Format_ExpandString, line, with, CALL(Card_Name, id));
        SHOW(line);
        YES_OR_NO(1, 0);
        return 0x77;
    case 0x77:
        if (!ANSWER) return 10;
        id = CALL(Card_FromKind, 0x22);
        SHOW_NAME(0x100, 0x13, id);
        return 0x6d;
    case 0x6d:
        if (CALL(Pick_ClickedOn, 0xf000f0)) {
            uint32_t player = PICKED_PLAYER, place = PICKED_PLACE;
            uint8_t *card = PLACE(player, place);
            id = ID(card);
            if (CALL(Place_CanTribute, OWNER(effect), player, place) && (player == OWNER(effect) || card[6] & 2)
                && CALL(Card_SameName, id, CALL(Card_FromKind, 0x22)) && CALL(Pick_IsConfirmed)) {
                CALL(Place_Tribute, player, place);
                return 0x64;
            }
        }
        return CANCELLED ? 0x77 : 0x6d;
    case 0x64: CALL(Selection_Open, OWNER(effect), 6, 0xf, 0); return 0x63;
    case 0x63:
        if (CALL(Selection_GetPickedType) == 1) {
            id = CALL(Table_GetEntry);
            extra = CALL(Hand_FindCard, OWNER(effect), id);
            id = CALL(Table_GetEntry, 1, 1, 0xb, extra);
            CALL(Summon_SpecialAsk, OWNER(effect), id, 1, 1, 0xb, extra);
        } else if (CALL(Selection_GetPickedType) == 2) {
            extra = OWNER(effect);
            id = CALL(Table_GetEntry, 1, 1, 0xd, extra);
            CALL(Summon_SpecialAsk, OWNER(effect), id, 1, 1, 0xd, extra);
        }
        return 0x61;
    case 0x61:
        if ((int)CALL(Selection_Build, OWNER(effect), 0x4b2, 0) <= 0) return 10;
        SHOW(0x3c);
        return 0x60;
    case 0x60: CALL(Selection_Open, OWNER(effect), 6, 0x4b2, 0); return 0x5f;
    case 0x5f:
        id = KIND(ID(CALL(Table_GetEntry)));
        if (CALL(CardBank_FindAndPost, OWNER(effect), id)) {
            send_message(OWN(effect) | 0x1f, id, COUNT(OWNER(effect), 4) & 0xff, 0);
            send_message(OWN(effect) | 0x60, 0, 0, 0);
        }
        return 10;
    }
    return 0;
}

/* Dragon Piper: the face-up cards of kind 0x148 in the spell zones are destroyed, and if any were,
 * every dragon lying face up in defense position turns around */
GAME_FN(0x583be0, CDECLCALL, uint16_t, Run_DragonPiper, (Effect *effect))
{
    if (effect->negated) return 0;
    switch (Ask_RunStep) {
    case 0x80: {
        uint32_t spell_zones = 0;
        for (uint32_t player = 0; player < 2; player++)
            for (uint32_t place = PLACE_SPELL; place < 10; place++)
                if (KIND(PLACE_OF(player, place)->card.id) == 0x148 && PLACE_OF(player, place)->face_up)
                    spell_zones |= 1u << (player * 16 + place);
        CALL(Field_DestroyBy, effect, spell_zones);
        return spell_zones ? 0x7f : 1;
    }
    case 0x7f:
        for (uint32_t player = 0; player < 2; player++)
            for (uint32_t place = 0; place < 5; place++)
                if (PLACE_OF(player, place)->card.id && PLACE_OF(player, place)->face_up && PLACE_OF(player, place)->defense
                    && (uint16_t)CALL(Monster_Race, player, place) == 1)   /* 1: dragon */
                    CALL(Effect_SwitchPosition, effect, player, place, 0, 0);
        return 1;
    }
    return 0;
}

/* wipes every monster from the field, both players' five places at once */
GAME_FN(0x584c80, CDECLCALL, uint32_t, Run_DestroyAllMonsters, (Effect *effect))
{
    if (effect->negated || Ask_RunStep != 0x80)
        return (uint32_t)(uintptr_t)effect & 0xffff0000u;

    uint32_t destroyed = CALL(Field_DestroyBy, effect, 0x1f001f);
    return (destroyed & 0xffff0000u) | 0x7fu;
}

/* Raigeki: destroys all five monsters of one player */
GAME_FN(0x584cb0, CDECLCALL, uint32_t, Run_Raigeki, (Effect *effect))
{
    if (effect->negated || Ask_RunStep != 0x80)
        return (uint32_t)(uintptr_t)effect & 0xffff0000u;

    uint32_t target = 1 - effect->player;
    uint32_t destroyed = CALL(Field_DestroyBy, effect, 0x1f << (target * 16));
    return (destroyed & 0xffff0000u) | 0x7fu;
}

/* destroys the card each of its two targets points at, as one bit each in a mask */
GAME_FN(0x5853b0, CDECLCALL, uint32_t, Run_BlastJuggler, (Effect *self)) {
    if (self->negated)
        return 0;

    uint32_t mask = 0;
    uint32_t spot = (uint32_t)self;
    for (uint32_t target = 0; target < 2; target++) {
        if (CALL(Effect_TargetIsThere, self, target, &spot) && CALL(Target_BlastJuggler, self, spot))
            mask |= 1u << (((spot << 4) + ((spot >> 8) & 0xffu)) & 31u);
    }
    return CALL(Field_DestroyBy, self, mask) & 0xffff0000u;
}

/* Dark Magician Knight's effect: destroys the face up monster it targeted if it is a Warrior */
GAME_FN(0x585bf0, CDECLCALL, uint16_t, Run_DarkMagicianKnight, (uint32_t param)) {
    if (((Effect *)(uintptr_t)param)->negated)
        return 0;
    Effect *cause = (Effect *)(uintptr_t)param;
    if (CALL(Effect_TargetIsThere, cause, 0, &param) != 0) {
        uint32_t spot = param;
        uint32_t player = spot & 0xffu;
        uint32_t place = (spot >> 8) & 0xffu;
        uint32_t offset = place * 0x90u + (player & 1u) * 0xd44u;
        if ((*(const uint32_t *)(uintptr_t)(ADDR(Place_Card) + offset) & 0xfffu) != 0 &&
            (*(const uint8_t *)(uintptr_t)(ADDR(Place_Flags) + offset) & 2u) != 0) {
            if ((uint16_t)CALL(Monster_Race, player, place) == 1u)
                CALL(Place_DestroyBy, cause, player, place);
        }
    }
    return 0;
}

/* Destroys the card this effect targets, unless Big Shield Gardna stops it */
GAME_FN(0x585c80, CDECLCALL, uint16_t, Run_DestroyTarget, (Effect *effect)) {
    uint32_t out = (uint32_t)effect;
    uint32_t player, place, id, v;

    if ((FIELD(uint8_t, effect, 0x4) & 4) != 0)
        return 0;
    if (CALL(Effect_TargetIsThere, effect, 0, (uint32_t)&out) == 0)
        return 0;
    player = out & 0xff;
    place = (out >> 8) & 0xff;
    if ((*(uint16_t *)(ADDR(Place_Card) + place * 0x90 + (player & 1) * 0xd44) & 0xfff) == 0)
        return 0;
    id = CALL(Card_Kind, (uint32_t)FIELD(uint16_t, effect, 0)) & 0xffff;
    if (id == KIND_TRIBUTE_TO_THE_DOOMED || id == KIND_THOUSAND_KNIVES) {
        if (CALL(Effect_GetsPastBigShieldGardna, effect, player, place) == 0)
            return 0;
    }
    v = CALL(Place_DestroyBy, effect, player, place);
    return v & 0xffff0000;
}

/* drops the card's lasting mark and links the other player's Cyber Dinosaur to it */
GAME_FN(0x585dc0, CDECLCALL, uint32_t, Run_SkullArchfiendOfLightning, (Effect *effect)) {
    uint32_t id = effect->id;
    uint32_t player = effect->player;
    uint32_t place = effect->place;

    uint32_t kind = CALL(Card_Kind, id, 1) & 0xffff;
    CALL(Place_PostMarkDrop, player, place, kind, 1);

    player = effect->player;
    place = effect->place;
    uint32_t here = TABLE_SPOT(player, place);
    uint32_t dinosaur = (1 - player) << 8 | KIND_CYBER_DINOSAUR;

    uint32_t card = CALL(Card_FromKind, KIND_SKULL_ARCHFIEND_OF_LIGHTNING, here, dinosaur);
    uint32_t link = CALL(Event_AddLink, effect->player, card, here, dinosaur);
    return link & 0xffff0000u;
}

/* Tiger Dragon: destroys its targets, unless it was negated */
GAME_FN(0x586040, CDECLCALL, uint16_t, Run_TigerDragon, (Effect *effect)) {
    if (effect->negated)
        return 0;

    uint32_t mask = 0;

    for (int32_t index = 0; index < effect->target_count; index++) {
        uint32_t spot;
        if (!CALL(Effect_TargetIsThere, effect, index, &spot))
            continue;

        uint32_t player = spot & 0xff;
        uint32_t place = (spot >> 8) & 0xff;

        if (CALL(Effect_IsTarget, effect, player, place))
            mask |= 1u << (((player << 4) + place) & 31);
    }

    CALL(Field_DestroyBy, effect, mask);
    return 0;
}

/* everything the card's own target check accepts */
GAME_FN(0x586540, CDECLCALL, uint32_t, Run_DestroyAllOfKind, (Effect *effect)) {
    uint32_t mask = 0;

    if (effect->negated) {
        return (uint32_t)effect & 0xffff0000u;
    }
    /* one bit per monster zone, the second player's in the top half */
    for (uint32_t player = 0; player < 2; player++) {
        for (uint32_t zone = 0; zone < 5; zone++) {
            if (CALL(Target_KindToDestroy, effect, TABLE_SPOT(player, zone)) != 0) {
                mask |= 1u << (player * 16 + zone);
            }
        }
    }
    return CALL(Field_DestroyBy, effect, mask) & 0xffff0000u;
}

/* Crush Card Virus: the other player's hand and monsters with 1500 or more attack are destroyed,
 * and a mark keeps it working on what is drawn for a few turns */
GAME_FN(0x5865c0, CDECLCALL, uint16_t, Run_CrushCard, (Effect *effect)) {
    uint32_t target = 1 - effect->player;
    if (effect->negated) {
        return 0;
    }
    /* the question's step in the low byte, how many cards are done in the high one */
    uint16_t state = GAME_VAR(uint16_t, ADDR(Ask_RunStep));

    switch (state & 0xff) {
    case 0x7e: {
        /* how long the mark lasts, a random bit decides between 4 and 5 turns */
        uint32_t turns = (((uint8_t)~effect->from ^ Duel_Phase) & 1) + 4;
        CALL(Player_AddMark, target, effect->id, (turns << 4) | LINK_MARK);
        return 0;
    }
    case 0x7f: {
        uint32_t index = state >> 8;
        if (index >= PLAYERS[target].hand_count) {
            return 0x7e;
        }
        uint32_t card = PLAYERS[target].hand[index].id;
        CALL(Event_ShowFlip, target, card);
        state = GAME_VAR(uint16_t, ADDR(Ask_RunStep));
        uint32_t kind = CALL(Card_Kind, card);
        CALL(Event_Post, EVENT_OF(target, EVENT_SHOW_HAND_CARD), kind, state >> 8, 0);
        if ((uint16_t)CALL(Card_Type, card) < TYPE_TRAP && (uint16_t)CALL(Card_Attack, card) >= 1500) {
            state = GAME_VAR(uint16_t, ADDR(Ask_RunStep));
            uint32_t spot = CALL(Card_At, target, PLACE_HAND, state >> 8);
            state = GAME_VAR(uint16_t, ADDR(Ask_RunStep));
            CALL(Hand_DestroyCard, target, state >> 8, spot, 1);
            return 0x7f;
        }
        state = GAME_VAR(uint16_t, ADDR(Ask_RunStep));
        GAME_VAR(uint16_t, ADDR(Ask_RunStep)) = (uint16_t)(((state & 0xff00) + 0x100) ^ (state & 0xff));
        return 0x7f;
    }
    case 0x80:
        for (uint32_t zone = 0; zone < 5; zone++) {
            Place *place = PLACE_OF(target, zone);
            uint32_t card = place->card.id;
            if (card == 0) {
                continue;
            }
            uint32_t face_up = place->face_up;
            CALL(Event_Post, EVENT_OF(effect->player, EVENT_LOOK_AT_CARD), target, zone << 8, 0);
            if (!face_up) {
                CALL(Place_Reveal, target, zone, 1);
                CALL(Event_ShowFlip, target, card);
                CALL(Event_Post, EVENT_OF(target, EVENT_WAIT), 30, 0, 0);
                if ((uint16_t)CALL(Card_Attack, card) < 1500) {
                    CALL(Place_Reveal, target, zone, 0);
                } else {
                    CALL(Place_DestroyBy, effect, target, zone);
                }
            } else if ((int32_t)CALL(Monster_Attack, target, zone) >= 1500) {
                CALL(Place_DestroyBy, effect, target, zone);
            }
        }
        state = GAME_VAR(uint16_t, ADDR(Ask_RunStep));
        GAME_VAR(uint16_t, ADDR(Ask_RunStep)) = state & 0xff;
        return 0x7f;
    }
    return 0;
}

/* Acid Trap Hole: the target is turned face up and destroyed unless its defense is over 2000;
 * the flip effects of the Immortal of Thunder and of Spear Cretin still run */
GAME_FN(0x5868a0, CDECLCALL, uint16_t, Run_AcidTrapHole, (Effect *effect)) {
    if (effect->negated)
        return 0;

    uint32_t target = CALL(Effect_GetTarget, effect, 0);
    uint32_t player = target & 0xff;
    uint32_t place = (target >> 8) & 0xff;
    uint32_t offset = place * sizeof(Place) + (target & 1) * sizeof(Player);    /* of that place in the table */

    uint8_t step = Ask_RunStep;
    uint32_t card = GAME_VAR(uint16_t, ADDR(Place_Card) + offset) & 0xfff;

    if (step == 0x7e) {
        if ((int32_t)CALL(Monster_Defense, player, place) > 2000)
            CALL(Place_TurnOverBy, effect, player, place, 0);
        else
            CALL(Place_DestroyBy, effect, player, place);
        return 1;
    }

    if (step == 0x7f) {
        CALL(Event_ShowFlip, player, card);
        CALL(Event_Post, EVENT_OF(player, EVENT_WAIT), 0xf, 0, 0);
        CALL(Field_RunCastleOfDarkIllusions, 0xffffffff);
        return 0x7e;
    }

    if (step == 0x80) {
        Effect flip;    /* the flip effect of the turned card */

        if (CALL(Effect_TargetIsThere, effect, 0, 0) == 0)
            return 0;

        /* it has to be a face-down monster in defense position */
        uint16_t flags = GAME_VAR(uint16_t, ADDR(Place_Flags) + offset);
        if ((flags & 1) == 0 || (flags & 2) != 0)
            return 0;

        uint32_t kind = CALL(Card_Kind, card) & 0xffff;
        if (kind != KIND_THE_IMMORTAL_OF_THUNDER && kind != KIND_SPEAR_CRETIN) {
            CALL(Place_TurnOverBy, effect, player, place, 1);
            return 0x7f;
        }

        CALL(Place_TurnOverBy, effect, player, place, 0);

        uint32_t word = GAME_VAR(uint32_t, ADDR(Place_Card) + offset);
        uint32_t position = GAME_VAR(uint8_t, ADDR(Place_Flags) + offset) & 3;
        uint32_t serial = Card_Serial(word);
        uint32_t about = ((position << 4 | (place & 0xf)) << 1) | (player & 1);
        uint32_t from = (player & 1) | ((place & 0x1f) << 1);

        flip.id = card;
        FIELD(uint32_t, &flip, 0x06) = 0;
        FIELD(uint32_t, &flip, 0x0a) = 0;
        FIELD(uint32_t, &flip, 0x0e) = 0;
        FIELD(uint32_t, &flip, 0x02) = 0;
        FIELD(uint16_t, &flip, 0x12) = 0;

        flip.from = from;
        flip.flags = (serial << 5) & 0x1fe0;
        flip.from = (flip.from & 0xdfff) | 0x1000;      /* its lasting effect */
        FIELD(uint16_t, &flip, 0x10) = serial;
        FIELD(uint16_t, &flip, 0x12) = about;

        CALL(Event_ShowEffect, player, card, place);
        CALL(Effect_AskCost, &flip, 0);
        CALL(Effect_AskTarget, &flip, 0);
        CALL(Effect_Run, &flip, 0);
        return 0x7f;
    }

    return 0;
}

/* Jigen Bakudan: outside the first main phase of its owner's turn it only leaves the field; otherwise
 * it destroys the owner's monsters and the other player takes half their total attack as damage */
GAME_FN(0x5870c0, CDECLCALL, uint16_t, Run_JigenBakudan, (Effect *effect)) {
    if (effect->negated) return 0;
    uint8_t turn = Duel_Phase;
    if ((effect->player ^ turn) & 1 || (turn & 0xe) != 2) {
        CALL(Event_Post, ((uint32_t)effect->from << 15) | EVENT_SET_EFFECT_READY, effect->place, 0, 0);
        return 0;
    }

    uint32_t total = 0;
    for (uint32_t place = 0; place < 5; place++)
        if (PLACE_OF(effect->player, place)->card.id) total += CALL(Monster_Attack, effect->player, place);
    CALL(Field_DestroyBy, effect, 0x1f << effect->player * 16);
    uint32_t damage = CALL(Half_RoundUp, total);
    CALL(Player_TakeDamage, 1 - effect->player, damage);
    return 0;
}

/* Barrel Dragon: three coin tosses, with two or more heads its target is destroyed */
GAME_FN(0x5871a0, CDECLCALL, uint16_t, Run_BarrelDragon, (Effect *effect)) {
    uint32_t target;
    if (effect->negated || !CALL(Effect_TargetIsThere, effect, 0, &target)) return 0;

    uint32_t heads = 0;
    int tails = 0;
    for (int toss = 0; toss < 3; toss++) {
        if (CALL(Rand_Range, 2)) heads |= 1u << toss;
        else tails++;
    }

    uint32_t from = effect->from;
    CALL(Event_Post, EVENT_OF(from & 1, EVENT_TOSS_COINS), 0, heads, from >> 1 & 0x1f);

    if (tails > 1) CALL(Place_DestroyBy, effect, target & 0xff, target >> 8 & 0xff);

    from = effect->from;
    uint32_t place = from >> 1 & 0x1f;
    if (PLACE_OF(from & 1, place)->card.id)
        CALL(Event_Post, EVENT_OF(from & 1, EVENT_SET_EFFECT_READY), place, 0, 0);
    return 0;
}

/* Ring of Destruction and Offerings to the Doomed, each with its price */
GAME_FN(0x587950, CDECLCALL, uint16_t, Run_DestroyFaceUp, (Effect *effect))
{
    uint32_t place;
    if (effect->negated || !CALL(Effect_TargetIsThere, effect, 0, &place)) return 0;
    uint32_t target_player = place & 0xff;
    uint32_t target_place = place >> 8 & 0xff;
    Place *target = PLACE_OF(target_player, target_place);
    if (!target->card.id || !target->face_up) return 0;
    uint32_t attack = CALL(Monster_Attack, target_player, target_place);
    switch (KIND(effect->id)) {
    case 0x3ab:
        CALL(Trigger_Hold);
        CALL(Place_DestroyBy, effect, target_player, target_place);
        CALL(Player_TakeDamage, 1 - effect->player, attack);
        send_message(effect->from << 15 | EVENT_LOSE_LIFE, attack, 1, 0);
        CALL(Trigger_Post, TURN_OF, 0x10, target_player << 16 | (attack & 0xffff));
        CALL(Trigger_Release);
        break;
    case 0x5ab:
        CALL(Place_DestroyBy, effect, target_player, target_place);
        CALL(Player_ChangeFlag, effect->player, PLAYER_FLAG_SKIP_DRAW, 1);
    }
    return 0;
}

/* the step to stay in when the player must pick again */
static uint32_t DestroyByAttack_WaitStep(void) {
    return (Input_Pressed & INPUT_CANCEL) ? 0x80 : 0x7f;
}

/* Widespread Ruin takes the strongest, Fissure the weakest */
GAME_FN(0x5883c0, CDECLCALL, uint16_t, Run_DestroyByAttack, (Effect *effect)) {
    int32_t best_attack = -1;
    int32_t matches = 0;
    uint32_t best_place = 0xffffffff;

    if (effect->negated) {
        return 0;
    }

    for (int i = 0; i < 5; i++) {
        if (CALL(Effect_IsTarget, effect, 1 - effect->player, i) == 0) {
            continue;
        }

        int32_t attack = (int32_t)CALL(Monster_Attack, 1 - effect->player, i);

        if (attack == best_attack) {
            matches++;
        } else {
            uint32_t kind = CALL(Card_Kind, effect->id) & 0xffff;

            if (kind == KIND_WIDESPREAD_RUIN) {
                if (best_attack < 0 || attack > best_attack) {
                    best_attack = attack;
                    best_place = i;
                    matches = 1;
                }
            } else if (kind == KIND_FISSURE) {
                if (best_attack < 0 || attack < best_attack) {
                    best_attack = attack;
                    best_place = i;
                    matches = 1;
                }
            }
        }
    }

    if (matches == 0) {
        return 0;
    }

    if (matches > 1) {
        uint32_t ask_step = Ask_RunStep;

        if (ask_step == 0x7f) {
            CALL(Hint_WrongTarget);

            if (CALL(Pick_ClickedOn, 0xe00000) == 0) {
                return DestroyByAttack_WaitStep();
            }

            uint32_t place = CURSOR.now.place;
            uint32_t index = CURSOR.now.index;
            uint32_t player = CURSOR.now.player;
            uint32_t spot = index + place;

            if (CALL(Effect_IsTarget, effect, player, spot) == 0) {
                return DestroyByAttack_WaitStep();
            }

            if ((int32_t)CALL(Monster_Attack, player, spot) != best_attack) {
                return DestroyByAttack_WaitStep();
            }

            uint32_t confirmed = CALL(Pick_IsConfirmed);
            if (confirmed == 0) {
                return DestroyByAttack_WaitStep();
            }

            uint32_t picked_place = GAME_VAR(uint8_t, ADDR(Cursor_Place));
            uint32_t picked_player = GAME_VAR(uint16_t, ADDR(Cursor_Player));
            uint32_t picked_index = GAME_VAR(uint8_t, ADDR(Cursor_Index));
            uint32_t high = confirmed & 0xffff0000;
            uint32_t event_spot = high | (picked_index << 8) | picked_place;
            uint32_t event_player = picked_player;
            uint32_t event_code = high | (effect->player << 15) | EVENT_LOOK_AT_CARD;

            CALL(Event_Post, event_code, event_player, event_spot, 0);

            best_place = spot;
        } else if (ask_step == 0x80) {
            uint32_t seats = Duel_Seats;

            if (((((seats >> 1) & 3) >> effect->player) & 1) == 0) {
                CALL(Dialog_SetText, 0x62);
                return 0x7f;
            }
        }
    }

    uint32_t target_player = 1 - effect->player;
    CALL(Place_DestroyBy, effect, target_player, best_place);

    return 0;
}

GAME_FN(0x588640, CDECLCALL, uint16_t, Run_TwoProngedAttack, (uint8_t *base)) {
    uint8_t *p = base;
    uint16_t flags = *(uint16_t *)(p + 4);
    if ((flags & 4) != 0 || (flags & 0xe000) != 0x6000)
        return 0;

    uint32_t mask = 0;
    if ((flags & 0xe000) != 0) {
        int32_t i = 0;
        do {
            if (CALL(Effect_TargetIsThere, p, i, &base) == 0)   /* the argument's slot gets the result */
                return 0;
            uint32_t v = (uint32_t)base;
            uint32_t sh = ((v >> 8) & 0xff) + (v << 4);
            mask |= 1u << (sh & 31);
            i++;
        } while (i < (int32_t)((uint32_t)(*(volatile uint16_t *)(p + 4)) >> 13));
    }

    CALL(Field_DestroyBy, (uint32_t)p, mask);
    return 0;
}

GAME_FN(0x589970, CDECLCALL, uint16_t, Run_FinalDestiny, (Effect *effect)) {
    if (effect->negated || Ask_RunStep != 0x80)
        return 0;
    CALL(Field_DestroyBy, effect, 0x7ff07ff);
    return 0x7f;
}

/* the lowest set bit of the answer, counted from one: which attribute was picked */
static uint32_t picked_attribute(uint32_t answer)
{
    uint32_t attribute = 1;
    if ((answer & 1) == 0) {
        uint32_t bit = 0;
        do {
            attribute++;
            bit++;
        } while ((answer & (1u << (bit & 31))) == 0);
    }
    return attribute;
}

/* Earthshaker: first the owner, then the other player pick an attribute, and every face-up
 * monster of it on either side is destroyed */
GAME_FN(0x58a690, CDECLCALL, uint16_t, Run_Earthshaker, (Effect *effect))
{
    if (effect->negated)
        return 0;

    switch (Ask_RunStep) {
    case 0x7d: {
        uint32_t attribute = picked_attribute((uint32_t)Question_Result);
        uint32_t places = 0;
        for (int i = 0; i < 2; i++) {
            uint32_t player;
            if (i == 0)
                player = 1 - (uint32_t)(FIELD(uint8_t, effect, 2) & 1);
            else
                player = (uint32_t)(FIELD(uint8_t, effect, 2) & 1);

            uint8_t *flags = (uint8_t *)ADDR(Place_Flags) + (player & 1) * SIDE;
            for (int place = 0; place < 5; place++) {
                if (ID(flags - 6) != 0 && (*flags & 2) != 0) {
                    if ((CALL(Monster_Attribute, player, (uint32_t)place) & 0xffff) == attribute)
                        places |= 1u << (((player << 4) + place) & 31);
                }
                flags += 0x90;
            }
        }
        CALL(Field_DestroyBy, effect, places);
        return 0;
    }
    case 0x7e: {
        uint32_t seats = GAME_VAR(uint32_t, ADDR(Duel_Seats));
        uint32_t computer = ((seats >> 1) & 3) >> (uint32_t)(FIELD(uint8_t, effect, 2) & 1);
        if ((~computer & 1) != 0) {
            uint32_t attribute = picked_attribute((uint32_t)Question_Result);
            uint32_t attribute_text = CALL(Card_AttributeText, attribute);
            uint8_t *line = (uint8_t *)guest_frame() + 0xc;
            CALL(Format_ExpandString, line, STR(0x108, "Your opponent selected \"@2%s@0\"."), attribute_text);
            CALL(Dialog_SetText, line);
        }
        return 0x7d;
    }
    case 0x7f:
        CALL(Question_Attribute, 1 - (uint32_t)(FIELD(uint8_t, effect, 2) & 1), 1, (uint32_t)Question_Result);
        return 0x7e;
    case 0x80:
        CALL(Question_Attribute, (uint32_t)(FIELD(uint8_t, effect, 2) & 1), 2, 0xff);
        return 0x7f;
    default:
        return 0;
    }
}

typedef struct CardRec CardRec;

struct CardRec {
    uint16_t id;       /* 0x00 */
    uint8_t pad02[2];  /* 0x02 */
    uint8_t flags;     /* 0x04 */
    uint8_t pad05[11]; /* 0x05 */
    uint16_t zone;     /* 0x10  bits 8..: side, bits 9..12: slot */
};
_Static_assert(offsetof(CardRec, id) == 0x00 &&
               offsetof(CardRec, flags) == 0x04 &&
               offsetof(CardRec, zone) == 0x10, "CardRec");

/* House of Adhesive Tape and Eatgaboon too */
GAME_FN(0x58d380, CDECLCALL, uint16_t, Run_TrapHole, (CardRec *card)) {
    uint16_t zone = card->zone;
    uint32_t player = (zone >> 8) & 1u;
    uint32_t slot = (zone >> 9) & 0xfu;

    if (card->flags & 4) {
        return 0;
    }

    uint32_t offset = 0x90u * slot + 0xd44u * player;
    uint32_t card_word = *(uint32_t *)(ADDR(Place_Card) + offset);
    if ((card_word & 0xfffu) == 0) {
        return card_word & 0xffff0000u;
    }
    if ((*(uint8_t *)(ADDR(Place_Flags) + offset) & 2) == 0) {
        return card_word & 0xffff0000u;
    }
    uint32_t serial = ((card_word >> 12) & 1u) + ((card_word >> 24) & 0x7fu) * 2u;
    if (serial != (uint32_t)(zone & 0xffu)) {
        return 0;
    }

    uint32_t kind = CALL(Card_Kind, (uint32_t)card->id) & 0xffffu;
    if (kind == KIND_HOUSE_OF_ADHESIVE_TAPE) {
        int32_t defense = (int32_t)CALL(Monster_Defense, player, slot);
        if (defense <= 500) {
            uint32_t result = CALL(Place_DestroyBy, card, player, slot);
            return result & 0xffff0000u;
        }
        return 0;
    }
    if (kind == KIND_EATGABOON) {
        int32_t attack = (int32_t)CALL(Monster_Attack, player, slot);
        if (attack <= 500) {
            uint32_t result = CALL(Place_DestroyBy, card, player, slot);
            return result & 0xffff0000u;
        }
        return 0;
    }
    if (kind == KIND_TRAP_HOLE) {
        int32_t attack = (int32_t)CALL(Monster_Attack, player, slot);
        if (attack >= 1000) {
            uint32_t result = CALL(Place_DestroyBy, card, player, slot);
            return result & 0xffff0000u;
        }
        return 0;
    }
    uint32_t result = CALL(Place_DestroyBy, card, player, slot);
    return result & 0xffff0000u;
}

/* is there a face up card in this place? */
static inline int Attacker_IsFaceUp(uint32_t player, uint32_t place) {
    Place *attacker = PLACE_OF(player, place);
    return attacker->card.id != 0 && attacker->face_up;
}

/* Mirror Force, Enchanted Javelin, Magic Cylinder and Mask of Weakness */
GAME_FN(0x58d660, CDECLCALL, uint32_t, Run_AgainstAttacker, (Effect *effect)) {
    /* the attack being answered: the attacker's player and place */
    const uint8_t *attack = (const uint8_t *)&effect->value;
    uint32_t player = attack[0];
    uint32_t place = attack[1];

    if (effect->negated)
        return 0;

    uint32_t kind = CALL(Card_Kind, effect->id) & 0xffff;

    if (kind > KIND_MAGIC_CYLINDER) {
        if (kind != KIND_MASK_OF_WEAKNESS || !Attacker_IsFaceUp(player, place))
            return 0;
        return CALL(Event_AddLink, effect->player, effect->id, (uint16_t)effect->value, LINK_STATS_MARK) & 0xffff0000;
    }

    if (kind == KIND_MAGIC_CYLINDER) {
        uint32_t flags = DUEL.flags;
        if ((flags & 1 << DUEL_FLAG_IN_DAMAGE) != 0 || (flags & 1 << DUEL_FLAG_ATTACK_DECLARED) == 0)
            return 0;
        if (!Attacker_IsFaceUp(player, place))
            return 0;
        CALL(Event_Post, EVENT_OF(player, EVENT_NEXT_ATTACK), place, 0, 0);
        uint32_t damage = CALL(Monster_Attack, player, place);
        return CALL(Player_TakeDamage, player, damage) & 0xffff0000;
    }

    if (kind == KIND_MIRROR_FORCE) {
        uint32_t places = 0;
        for (uint32_t i = 0; i < 5; i++) {
            Place *monster = PLACE_OF(player, i);
            if (monster->card.id != 0 && !monster->defense)
                places |= 1u << ((player * 16 + i) & 31);
        }
        return CALL(Field_DestroyBy, effect, places) & 0xffff0000;
    }

    if (kind == KIND_ENCHANTED_JAVELIN) {
        uint32_t flags = DUEL.flags;
        if ((flags & 1 << DUEL_FLAG_IN_DAMAGE) != 0 || (flags & 1 << DUEL_FLAG_ATTACK_DECLARED) == 0)
            return 0;
        if (!Attacker_IsFaceUp(player, place))
            return 0;
        uint32_t attacking = CALL(Monster_Attack, player, place);
        return CALL(Player_GainLife, effect->player, attacking) & 0xffff0000;
    }

    return (kind - KIND_ENCHANTED_JAVELIN) & 0xffff0000;
}

/* Works on the monster that is in a fight: Fighter1_Flags holds its spot, Fighter2's lies 16 bytes below. */
GAME_FN(0x58de30, CDECLCALL, uint32_t, Run_DestructionPunch, (Effect *effect)) {
    if (effect->negated) return 0;

    uint32_t turn = DUEL.phase.player;
    uint16_t fighter = GAME_VAR(uint16_t, ADDR(Fighter1_Flags) - (turn << 4));
    Place *fighter_place = PLACE_OF(fighter & 1, (fighter >> 1) & 7);

    if (fighter_place->card.id != 0)
        return CALL(Event_AddLink, effect->player, effect->id, TABLE_SPOT(fighter & 1, (fighter >> 1) & 7), LINK_MARK) & 0xffff0000;
    return fighter_place->card.word & 0xffff0000;
}

/* Makiu: its player takes no battle damage this turn, and any of the other player's face-up
 * monsters with defense no higher than the targeted one's attack is destroyed */
GAME_FN(0x58e850, CDECLCALL, uint32_t, Run_Makiu, (Effect *effect))
{
    uint32_t result = CALL(Player_ChangeFlag, effect->player, PLAYER_FLAG_NO_BATTLE, 1);
    if (effect->negated) return result & 0xffff0000u;

    uint32_t spot = 0;
    if ((int32_t)CALL(Effect_TargetIsThere, effect, 0, &spot) == 0) return 0;
    uint32_t player = spot & 0xff;
    uint32_t place = spot >> 8 & 0xff;
    if (CALL(Target_Makiu, effect, spot) == 0) return 0;

    uint32_t attack = CALL(Monster_Attack, player, place);
    uint32_t other = ~player & 1;
    uint32_t doomed = 0;
    uint8_t *place_flags = (uint8_t *)ADDR(Place_Flags) + other * 0xd44;
    for (int32_t i = 0; i < 5; i++) {
        if ((FIELD(uint32_t, place_flags, -6) & 0xfff) != 0 && (FIELD(uint8_t, place_flags, 0) & 2) != 0) {
            uint32_t defense = CALL(Monster_Defense, 1 - player, (uint32_t)i);
            if ((int32_t)defense <= (int32_t)attack)
                doomed |= 1u << (((uint32_t)i - (player << 4) + 0x10) & 31);
        }
        place_flags += 0x90;
    }
    uint32_t destroyed = CALL(Field_DestroyBy, effect, doomed);
    return destroyed & 0xffff0000u;
}

GAME_FN(0x58f830, CDECLCALL, uint32_t, Run_FireFistBear, (Effect *effect)) {
    uint32_t target = CALL(Effect_GetTarget, effect, 0);
    uint32_t player = target & 0xff;
    uint32_t place = (target >> 8) & 0xff;
    Place *spot = PLACE_OF(player, place);
    uint32_t card_id = spot->card.id;
    uint32_t mode = Ask_RunStep;

    if (mode == 0x7e) {
        uint32_t result;
        if (CALL(Card_IsEffectMonster, card_id) != 0)
            result = CALL(Place_DestroyBy, effect, player, place);
        else
            result = CALL(Place_Reveal, player, place, 0);
        return result & 0xffff0000u;
    }
    if (mode == 0x7f) {
        CALL(Event_ShowFlip, player, card_id);
        uint32_t event = EVENT_OF(player, EVENT_WAIT);
        uint32_t result = CALL(Event_Post, event, 0xf, 0, 0);
        return (result & 0xffff0000u) | 0x7e;
    }
    if (mode == 0x80) {
        uint32_t result = CALL(Effect_TargetIsThere, effect, 0, 0);
        if (result != 0 && !spot->face_up && spot->defense) {
            result = CALL(Place_Reveal, player, place, 1);
            return (result & 0xffff0000u) | 0x7f;
        }
        return result & 0xffff0000u;
    }
    return 0;
}

GAME_FN(0x58f940, CDECLCALL, uint16_t, Run_LadybugOfDoom, (uint8_t *param)) {
    uint32_t mask = 0;
    uint32_t esi = 0;
    uint32_t i = 0;

    if ((FIELD(uint8_t, param, 4) & 4u) != 0) {
        return 0;
    }

    do {
        uint32_t b = FIELD(uint8_t, param, 2) & 1u;
        uint32_t idx = esi + 0xd44u * (1u - b);
        uint32_t word = GAME_VAR(uint16_t, ADDR(Place_Card) + idx);
        uint8_t flags = GAME_VAR(uint8_t, ADDR(Place_Flags) + idx);

        if ((flags & 2u) != 0) {
            uint32_t r = CALL(Card_Level, word & 0xfffu);
            if ((r & 0xffffu) == 4u) {
                uint32_t b2 = FIELD(uint8_t, param, 2) & 1u;
                uint32_t shift = (i + 0x10u - (b2 << 4)) & 31u;
                mask |= 1u << shift;
            }
        }

        esi += 0x90u;
        ++i;
    } while ((int32_t)esi < 0x2d0);

    CALL(Field_DestroyBy, param, mask);
    return 0;
}

GAME_FN(0x591040, CDECLCALL, uint16_t, Run_SkullLair, (Effect *effect)) {
    if (effect->negated) return 0;
    if (PLACE_OF(effect->player, effect->place)->card.id != effect->id) return 0;
    if (effect->targets[0] == 0) return 0;

    uint32_t step = Ask_RunStep;
    if (step == 0x80) {
        if (CALL(Effect_CountTargets, effect) == 0) return 0;
        if (!IS_COMPUTER(effect->player)) {
            CALL(Dialog_SetText, STR(0x6d, "Designate a monster that you wish to destroy."));
            return 0x7f;
        }
        for (uint32_t i = 0; i < 2; i++) {
            uint32_t target_player = effect->player ^ (i == 0 ? 1 : 0);
            for (uint32_t place = 0; place <= 4; place++) {
                if (CALL(Effect_IsTarget, effect, target_player, place) == 0) continue;
                CALL(Event_Post, EVENT_OF(effect->player, EVENT_LOOK_AT_CARD), target_player, place << 8, 0);
                CALL(Place_DestroyBy, effect, target_player, place);
                return 0;
            }
        }
        return 0;
    }
    if (step == 0x7f) {
        if (Input_Pressed & INPUT_CANCEL) return 0x80;
        CALL(Hint_WrongTarget);
        if (CALL(Pick_ClickedOn, 0xe000e0) == 0) return 0x7f;

        uint32_t place = Cursor_Index + Cursor_Place;
        uint32_t player = Cursor_Player;
        if (CALL(Target_SkullLair, effect, ((place & 0xff) << 8) | (player & 0xff)) == 0) return 0x7f;
        if (CALL(Pick_IsConfirmed) == 0) return 0x7f;

        uint32_t arg_player = GAME_VAR(uint16_t, ADDR(Cursor_Player));
        uint32_t arg_index = GAME_VAR(uint8_t, ADDR(Cursor_Index));
        uint32_t arg_place = GAME_VAR(uint8_t, ADDR(Cursor_Place));
        CALL(Event_Post, EVENT_OF(effect->player, EVENT_LOOK_AT_CARD), arg_player, (arg_index << 8) | arg_place, 0);
        CALL(Place_DestroyBy, effect, player, place);
        return 0;
    }
    return 0;
}
