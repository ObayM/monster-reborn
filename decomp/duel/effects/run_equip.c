/* Equips, changed attack and defense, control of monsters */
#include "../../cards.h"

/* the slot descriptor this effect is given */
typedef struct {
    uint16_t card_id;   /* 0x00  which card the spot must hold */
    uint16_t spot;      /* 0x02  player in bit 0, place in bits 1 to 5 */
    uint8_t flags;      /* 0x04 */
} SlotEntry;
_Static_assert(offsetof(SlotEntry, spot) == 2, "spot");
_Static_assert(offsetof(SlotEntry, flags) == 4, "flags");

/* Checks that the spot holds that card face up, marks its effect ready and links every face-up
 * Hitotsu-Me Giant on the table to it; always reports 0 in AX */
GAME_FN(0x584040, CDECLCALL, uint16_t, Run_CastleOfDarkIllusions, (SlotEntry *slot)) {
    if (slot->flags & 4)
        return 0;

    uint16_t spot = slot->spot;
    uint32_t spot_player = spot & 1u;
    uint32_t spot_place = (spot >> 1) & 0x1fu;
    Place *self = PLACE_OF(spot_player, spot_place);

    if (self->card.id != slot->card_id)
        return 0;
    if (!self->face_up)
        return 0;

    CALL(Event_Post, ((uint32_t)spot << 15) | EVENT_SET_EFFECT_READY, spot_place, 0, 0);

    uint32_t result = 0;
    for (uint32_t player = 0; player < 2; player++) {
        result = player;
        for (uint32_t place = 0; place < 5; place++) {
            Place *there = &PLAYERS[player].places[place];
            if (there->card.id != 0 && there->face_up) {
                result = CALL(Monster_Race, player, place);
                if ((uint16_t)result == KIND_HITOTSU_ME_GIANT) {
                    uint16_t giant_spot = slot->spot;
                    result = CALL(Event_AddLink, (uint32_t)giant_spot & 1u,
                                  TABLE_SPOT(giant_spot & 1u, (giant_spot >> 1) & 0x1fu),
                                  TABLE_SPOT(player, place), LINK_WHILE_OUT);
                }
            }
        }
    }
    return result & 0xffff0000u;
}

/* Jurrac Tyrannus' effect adds a link of kind 0xc at its own place */
GAME_FN(0x5844c0, CDECLCALL, uint32_t, Run_JurracTyrannus, (Effect *effect)) {
    uint32_t spot = TABLE_SPOT(effect->player, effect->place);
    uint32_t result = CALL(Event_AddLink, effect->player, effect->id, spot, LINK_STATS_MARK);
    return result & 0xffff0000u;
}

/* equips the effect's card to its target */
GAME_FN(0x584500, CDECLCALL, uint32_t, Run_Equip, (Effect *effect)) {
    if (PLACE_OF(effect->player, effect->place)->card.id != effect->id)
        return 0;

    uint32_t target = (uint32_t)(uintptr_t)effect;  /* Effect_TargetIsThere replaces it with the target's place */
    if (CALL(Effect_TargetIsThere, effect, 0, &target) == 0) {
        FIELD(uint8_t, effect, 4) |= 8;
        return 0;
    }
    if (CALL(Target_Equip, effect, target) == 0) {
        FIELD(uint8_t, effect, 4) |= 8;
        return 0;
    }

    uint32_t type = CALL(Card_Type, effect->id);
    if ((uint16_t)type == TYPE_TRAP && (effect->flags & 4)) {
        effect->flags |= 8;
        return type & 0xffff0000u;
    }

    CALL(Place_LinkEquip, effect->player, TABLE_SPOT(effect->player, effect->place), target);

    uint32_t kind = CALL(Card_Kind, effect->id) & 0xffff;
    if (kind != KIND_7_COMPLETED && kind != KIND_SCROLL_OF_BEWITCHMENT)
        return 0;

    uint16_t from = effect->from;
    uint32_t posted = CALL(Event_Post, (uint32_t)from << 15 | EVENT_SET_VALUE,
                           (from >> 1) & 0x1f, effect->targets[1], 0);
    return posted & 0xffff0000u;
}

/* Either run the equip, or, as an effect of its own, put the card from the graveyard on top of the deck */
GAME_FN(0x584610, CDECLCALL, uint32_t, Run_EquipOrToDeckTop, (Effect *effect, uint32_t step)) {
    if (effect->part != 2)
        return CALL(Run_Equip, effect, step);

    return CALL(Grave_ToDeck, effect->player, effect->serial, 1) & 0xffff0000u;
}

/* As an effect of its own, the Black Pendant costs the other player 500 life points */
GAME_FN(0x584660, CDECLCALL, uint32_t, Run_BlackPendant, (Effect *effect, uint32_t step)) {
    if (effect->part != 2)
        return CALL(Run_Equip, effect, step);

    return CALL(Player_TakeDamage, 1 - effect->player, 500) & 0xffff0000u;
}

/* a field spell's effect: it claims the field square, driving out the other player's field card */
GAME_FN(0x584a90, CDECLCALL, uint16_t, Run_FieldCard, (Effect *effect)) {
    uint32_t owner = effect->player;
    uint32_t other_id = PLACE_OF(1 - owner, PLACE_FIELD)->card.id;
    if (PLACE_OF(owner, effect->place)->card.id != effect->id) return 0;
    if (other_id && PLACE_OF(1 - owner, PLACE_FIELD)->face_up)
        CALL(Place_DestroyBy, effect, 1 - owner, PLACE_FIELD);

    for (uint32_t player = 0; player < 2; player++)
        for (uint32_t place = 0; place < PLACE_SPELL; place++) {
            Place *spot = PLACE_OF(player, place);
            if (!spot->card.id || !spot->face_up) continue;
            uint32_t from_spot = TABLE_SPOT(effect->player, effect->place);
            CALL(Event_AddLink, effect->player, from_spot, TABLE_SPOT(player, place), LINK_FIELD);
        }

    if (effect->id == other_id) return 0;
    uint32_t terrain = CALL(Terrain_FromKind, KIND(effect->id));
    CALL(Event_Post, EVENT_OF(effect->player, EVENT_SET_TERRAIN), terrain, 1, 0);
    if (KIND(other_id) != KIND_UMI) return 0;

    /* while Umi is out, Tornado Wall destroys every face-up spell and trap on the table */
    uint32_t places = 0;
    for (uint32_t player = 0; player < 2; player++)
        for (uint32_t place = PLACE_SPELL; place <= PLACE_FIELD; place++) {
            Place *spot = PLACE_OF(player, place);
            if (KIND(spot->card.id) == KIND_TORNADO_WALL && spot->face_up && !spot->negated)
                places |= 1u << (player * 16 + place);
        }
    CALL(Field_DestroyBy, effect, places);
    return 0;
}

/* Spellbinding Circle and Shadow Spell */
GAME_FN(0x585200, CDECLCALL, uint16_t, Run_BindTarget, (Effect *effect))
{
    /* Effect_TargetIsThere reports the target's spot back here, so the effect pointer is kept in card */
    Effect *card = effect;
    uint16_t from = card->from;
    uint32_t player = from & 1;
    uint32_t place = (from >> 1) & 0x1f;
    uint32_t table = *(uint32_t *)(ADDR(Place_Card) + place * 0x90 + player * 0xd44);

    if ((uint16_t)(table & 0xfff) != *(uint16_t *)card)
        return 0;

    if (CALL(Effect_TargetIsThere, card, 0, &effect) == 0)
        return 0;

    uint16_t kind = (uint16_t)CALL(Card_Kind, *(uint16_t *)card);
    uint32_t link = (kind == KIND_SHADOW_SPELL) ? LINK_WHILE_OUT : LINK_TARGET;

    from = card->from;
    uint32_t spot = TABLE_SPOT(from & 1, (from >> 1) & 0x1f);
    CALL(Event_AddLink, from & 1, spot, (uint32_t)(uintptr_t)effect, link);

    return 0;
}

/* Relinquished's effect: absorb the targeted monster, or send it to the graveyard when there is no room */
GAME_FN(0x586fb0, CDECLCALL, uint16_t, Run_Relinquished, (Effect *effect))
{
    /* the out slot starts out holding the effect pointer itself, as the original does */
    uint32_t target = (uint32_t)(uintptr_t)effect;

    if (effect->negated)
        return 0;

    uint16_t from = effect->from;
    CALL(Event_Post, ((uint32_t)from << 15) | EVENT_SET_EFFECT_READY, (from >> 1) & 0x1f, 0, 0);

    if (CALL(Effect_TargetIsThere, effect, 0, &target) == 0)
        return 0;

    int32_t zone = CALL(Field_FindFreeSpellZone, effect->player);

    from = effect->from;
    Place *holder = PLACE_OF(from & 1, (from >> 1) & 0x1f);
    if (holder->card.id != 0 && holder->face_up && zone >= 0) {
        CALL(Place_SendBy, effect, target & 0xff, (target >> 8) & 0xff, 1 - (target & 0xff), (uint32_t)zone);

        from = effect->from;
        uint32_t link_place = ((uint32_t)(uintptr_t)effect & 0xffff0000u) | (from & 1);
        CALL(Place_LinkCard, from & 1, ((uint32_t)zone & 0xff) << 8 | link_place,
             ((from >> 1) & 0x1f) << 8 | link_place, LINK_ABSORBED);
    } else {
        CALL(Place_SendToGraveBy, effect, target & 0xff, (target >> 8) & 0xff);
    }
    return 0;
}

/* Lightforce Sword: take a card of the other player's hand and keep it out of play, face down, for a few turns */
GAME_FN(0x587e80, CDECLCALL, uint16_t, Run_LightforceSword, (Effect *effect))
{
    if (effect->negated) return 0;

    switch (Ask_RunStep) {
    case 0x80:  /* pick a random card of the other player's hand */
        if (!PLAYER_OF(1 - effect->player)->hand_count) return 0;
        CALL(Question_RandomHandCard, 1 - effect->player, 0);
        return 0x7f;

    case 0x7f: {  /* banish it and mark until when it comes back */
        Card *picked = (Card *)CALL(Card_At, 1 - effect->player, PLACE_HAND, Question_Result);
        uint32_t turns_left = 6 + (TURN_OF != 1 - effect->player);
        CALL(Player_AddMark, 1 - effect->player, effect->id, SERIAL(picked->word) << 8 | turns_left << 4 | LINK_MARK);
        CALL(Card_Banish, 1 - effect->player, picked, 0x81);
        break;
    }
    }
    return 0;
}

/* Shield & Sword: marks every face up monster so its attack and defense are swapped */
GAME_FN(0x5881d0, CDECLCALL, uint16_t, Run_ShieldAndSword, (Effect *effect))
{
    if (effect->negated)
        return 0;

    uint8_t *frame = (uint8_t *)guest_frame();
    /* original's [esp+0x14] after pushing edi, ebx, ebp, esi is 0x8 past the
       post-prologue (push edi) esp */
    uint32_t *slot = (uint32_t *)(frame + 0x8);
    *slot = 0;

    uint32_t result = 0;
    for (uint32_t player = 0; player < 2; player++) {
        result = 0;
        for (uint32_t place = 0; place < 5; place++) {
            Place *spot = PLACE_OF(player, place);
            if (spot->card.id != 0 && spot->face_up)
                result = CALL(Place_AddLinkFrom, effect->player, effect->id,
                              TABLE_SPOT(player, place), LINK_STATS_MARK);
        }
        *slot = player + 1;
    }
    return result & 0xffff0000;
}

GAME_FN(0x588ae0, CDECLCALL, uint16_t, Run_ChangeTargetStats, (uint8_t *arg)) {
    uint8_t *card = arg;
    uint32_t ebx, idx, bit, word;

    if (FIELD(uint8_t, card, 4) & 4) {
        return 0;
    }
    if (CALL(Effect_TargetIsThere, card, 0, &arg) == 0) {
        return 0;
    }
    ebx = (uint32_t)(uintptr_t)arg;
    idx = ((ebx >> 8) & 0xff) * 0x90 + (ebx & 1) * 0xd44;
    if ((FIELD(uint8_t, (void *)ADDR(Place_Flags), idx) & 2) == 0) {
        return 0;
    }
    if ((FIELD(uint32_t, (void *)ADDR(Place_Card), idx) & 0xfff) == 0) {
        return 0;
    }
    bit = FIELD(uint8_t, card, 2) & 1;
    word = FIELD(uint16_t, card, 0);
    CALL(Place_AddLinkFrom, bit, word, ebx, 0xc);
    return 0;
}

/* Change of Heart: the target monster fights for the other side from now on */
GAME_FN(0x589200, CDECLCALL, uint16_t, Run_ChangeOfHeart, (Effect *effect)) {
    uint32_t spot;
    uint32_t target, target_player, target_place, kind, card_id, link;
    if (effect->negated) return 0;
    if (CALL(Effect_TargetIsThere, effect, 0, &spot) == 0) return 0;
    target = spot;
    target_player = target & 0xff;
    target_place = (target >> 8) & 0xff;
    if (target_player == (uint32_t)(FIELD(uint8_t, effect, 2) & 1)) return 0;
    if ((*(const uint32_t *)(ADDR(Place_Card) + target_place * 0x90
        + (target_player & 1) * 0xd44) & 0xfff) == 0) return 0;
    if (CALL(Effect_GetsPastBigShieldGardna, effect, target_player, target_place) == 0) return 0;
    kind = CALL(Card_Kind, effect->id) & 0xffff;
    CALL(Place_PostMarkDrop, target_player, target_place, kind, 1);
    link = ((uint32_t)(FIELD(uint8_t, effect, 2) & 1) << 8) | LINK_MARK;
    card_id = effect->id;
    CALL(Event_AddLink, target_player, card_id, target & 0xffff, link);
    return 0;
}

/* Snatch Steal: tie the equip link to the monster it steals, or let the card go to the graveyard */
GAME_FN(0x5899a0, CDECLCALL, uint16_t, Run_SnatchSteal, (Effect *effect)) {
    if (PLACE_OF(effect->player, effect->place)->card.id != effect->id)
        return 0;

    Effect *self = effect;
    uint32_t *out = (uint32_t *)&effect;    /* the looked-up spot lands in the argument slot */
    if (CALL(Effect_TargetIsThere, self, 0, out) == 0)
        return 0;

    uint16_t from = self->from;     /* read again, the call may have changed it */
    uint32_t spot = *out;
    uint32_t target_player = spot & 0xff;
    uint32_t target_place = (spot >> 8) & 0xff;

    if (target_player == (from & 1)) {
        FIELD(uint8_t, self, 4) |= 8;   /* to_grave: the card goes to the graveyard */
        return 0;
    }

    Place *target = PLACE_OF(target_player, target_place);
    if (target->card.id == 0 || !target->face_up) {
        FIELD(uint8_t, self, 4) |= 8;
        return 0;
    }

    CALL(Place_LinkEquip, from & 1, TABLE_SPOT(from & 1, (from >> 1) & 0x1f), spot & 0xffff);
    return 0;
}

/* Tailor of the Fickle: the chosen equip card may jump from its monster to the other chosen one */
GAME_FN(0x589c70, CDECLCALL, uint16_t, Run_TailorOfTheFickle, (Effect *effect, Effect *equip_card)) {
    uint8_t *frame;
    uint32_t ok;
    uint32_t equip_spot;
    uint32_t monster_spot;
    uint32_t equip_player;
    uint32_t equip_place;
    uint32_t monster_player;
    uint32_t monster_place;
    uint32_t own_spot;
    uint8_t state_flags;

    if (effect->negated)
        return 0;

    frame = (uint8_t *)guest_frame();

    ok = CALL(Effect_TargetIsThere, effect, 0, frame + 0x10);
    if (ok == 0)
        return 0;

    ok = CALL(Effect_TargetIsThere, effect, 1, frame + 0x14);
    if (ok == 0)
        return 0;

    /* both targets must still be there; the calls left their spots in the frame */
    equip_spot = *(volatile uint32_t *)(frame + 0x10);
    monster_spot = *(volatile uint32_t *)(frame + 0x14);

    equip_player = equip_spot & 0xffu;
    equip_place = (equip_spot >> 8) & 0xffu;
    monster_player = monster_spot & 0xffu;
    monster_place = (monster_spot >> 8) & 0xffu;

    ok = CALL(Target_TailorOfTheFickle, effect, equip_spot);
    if (ok == 0)
        return 0;

    ok = CALL(Place_EquipFits, equip_player, equip_place, monster_player, monster_place);
    if (ok == 0)
        return 0;

    ok = CALL(Place_AttachedTo, equip_player, equip_place);
    if ((ok & 0xffffu) == monster_spot)
        return 0;

    state_flags = *(volatile uint8_t *)(ADDR(Place_State) + equip_place * 0x90u + (equip_player & 1u) * 0xd44u);
    if ((state_flags & (1 << PLACE_FLAG_IN_USE)) == 0)
        goto move_link;

    ok = CALL(Place_AttachedTo, equip_player, equip_place);
    if ((ok & 0xffffu) != 0xffffu)
        goto move_link;

    /* the equip card's own place, as the effect records it */
    own_spot = *(volatile uint16_t *)((uint8_t *)equip_card + 2);
    if (equip_player != (own_spot & 1u))
        return 0;
    if (equip_place != ((own_spot >> 1) & 0x1fu))
        return 0;

    *(volatile uint16_t *)((uint8_t *)equip_card + 6) = *(volatile uint16_t *)((uint8_t *)effect + 8);
    return 0;

move_link:
    CALL(Place_MoveLinkTo, equip_spot, monster_spot);
    return 0;
}

GAME_FN(0x58afe0, CDECLCALL, uint16_t, Run_PowerUpSelf, (Effect *effect))
{
    if (effect->negated) return 0;
    CALL(Event_AddLink, effect->player, effect->id, TABLE_SPOT(effect->player, effect->place), LINK_STATS_MARK);
    send_message(effect->from << 15 | EVENT_SET_EFFECT_READY, effect->place, 0, 0);
    return 0;
}

/* Gives one monster half of the other's attack */
GAME_FN(0x58c950, CDECLCALL, uint16_t, Run_Riryoku, (Effect *effect))
{
    if (effect->negated) return 0;
    uint32_t source;
    if (!CALL(Effect_TargetIsThere, effect, 0, &source)) return 0;
    uint32_t target;
    if (!CALL(Effect_TargetIsThere, effect, 1, &target)) return 0;

    uint32_t source_player = source & 0xff;
    uint32_t source_place = source >> 8 & 0xff;
    uint32_t target_player = target & 0xff;
    uint32_t target_place = target >> 8 & 0xff;

    int32_t half = (int32_t)CALL(Half_RoundUp, CALL(Monster_Attack, source_player, source_place)) / 5;
    if (!PLACE_OF(source_player, source_place)->face_up) return 0;
    if (!PLACE_OF(target_player, target_place)->face_up) return 0;

    uint32_t value = (uint32_t)half | 0x4000u;
    uint32_t player = effect->player;
    CALL(Place_AddLinkFrom, player, value, source, LINK_STATS_MARK);
    CALL(Place_AddLinkFrom, effect->player, value, target, LINK_STATS_MARK | 0x100);
    return 0;
}

/* Kunai with Chain: one step of its questions, turning the picked monster and equipping itself to it. */
GAME_FN(0x58cca0, CDECLCALL, uint16_t, Run_KunaiWithChain, (Effect *effect)) {
    uint16_t flags = FIELD(uint16_t, effect, 0x04);

    if ((flags & 4) != 0) {
        effect->flags = flags | 8;
        return 0;
    }

    uint32_t step = Ask_RunStep;
    if (step != 0x7f) {
        if (step != 0x80) {
            return 0;
        }

        if (effect->targets[2] != 2) {
            uint32_t target_player = FIELD(uint8_t, effect, 0x10);
            uint32_t target_place = FIELD(uint8_t, effect, 0x11);
            uint32_t where = target_place * 0x90u + (target_player & 1u) * 0xd44u;

            if (((FIELD(uint32_t, (uint8_t *)ADDR(Place_Card), where) & 0xfffu) != 0) &&
                ((FIELD(uint8_t, (uint8_t *)ADDR(Place_Flags), where) & 1u) == 0) &&
                ((uint32_t)(FIELD(uint8_t, effect, 0x02) & 1u) != target_player)) {
                CALL(Effect_SwitchPosition, effect, target_player, target_place, 0u, 0u);
            }
        }
        return 0x7f;
    }

    if (effect->targets[2] == 1) {
        effect->flags = flags | 8;
        return 0;
    }

    uint32_t target = CALL(Effect_GetTarget, effect, 0u);
    uint32_t target_player = target & 0xffu;
    uint32_t target_place = (target >> 8) & 0xffu;
    uint32_t where = target_place * 0x90u + (target_player & 1u) * 0xd44u;

    if (((FIELD(uint32_t, (uint8_t *)ADDR(Place_Card), where) & 0xfffu) != 0) &&
        ((FIELD(uint8_t, (uint8_t *)ADDR(Place_Flags), where) & 2u) != 0)) {
        uint32_t from = FIELD(uint8_t, effect, 0x02);
        if ((from & 1u) == target_player) {
            CALL(Place_LinkEquip, from & 1u, TABLE_SPOT(from & 1u, (from >> 1) & 0x1fu), target);
            return 0;
        }
    }

    FIELD(uint8_t, effect, 0x04) = (uint8_t)(FIELD(uint8_t, effect, 0x04) | 8u);
    return 0;
}

typedef struct Obj {
    uint16_t w0; /* 0x00 */
    uint16_t w2; /* 0x02 */
} Obj;
_Static_assert(offsetof(Obj, w0) == 0 && offsetof(Obj, w2) == 2, "Obj");

GAME_FN(0x58cdf0, CDECLCALL, uint32_t, Run_EquipToAttacker, (Obj *param)) {
    volatile Obj *p = (volatile Obj *)param;
    uint32_t firstBit = ((volatile uint8_t *)param)[2] & 1u;
    int32_t res = (int32_t)CALL(Field_FindFreeSpellZone, firstBit);

    if (res < 0) {
        uint32_t w2 = p->w2;
        uint32_t w0 = p->w0;
        CALL(Place_Destroy, w2 & 1u, (w2 >> 1) & 0x1fu, 0u, w0);
    } else {
        uint8_t globalByte = GAME_VAR(uint8_t, ADDR(Battle_State));
        uint32_t retLow = (uint32_t)res & 0xffu;
        uint32_t w2 = p->w2;
        uint32_t b = w2 & 0xffu;

        uint32_t arg3 = (retLow << 8) | (((uint32_t)globalByte >> 1) & 1u);
        uint32_t arg2 = (((b >> 1) & 0x1fu) << 8) | (b & 1u);
        uint32_t arg1 = w2 & 1u;
        CALL(Place_MoveTo, arg1, arg2, arg3);

        uint32_t globalWord = GAME_VAR(uint16_t, ADDR(Battle_State));
        uint32_t postBit = ((volatile uint8_t *)param)[2] & 1u;
        uint32_t arg3b = globalWord & 0x0701u;
        uint32_t arg2b = (retLow << 8) | ((globalWord >> 1) & 1u);
        CALL(Place_LinkEquip, postBit, arg2b, arg3b);
    }

    uint32_t ev = CALL(Event_Post, 0x39u, 0u, 0u, 0u);
    return ev & 0xffff0000u;
}

/* Mystic Box: gives control of the second target and destroys the first. */
GAME_FN(0x58dfe0, CDECLCALL, uint16_t, Run_MysticBox, (Effect *effect)) {
    if (effect->negated || effect->target_count != 2) return 0;

    uint32_t spot1 = CALL(Effect_GetTarget, effect, 0);
    uint32_t spot2 = CALL(Effect_GetTarget, effect, 1);
    uint32_t player1 = spot1 & 0xff;
    uint32_t place1 = spot1 >> 8 & 0xff;
    uint32_t player2 = spot2 & 0xff;
    uint32_t place2 = spot2 >> 8 & 0xff;

    if (Ask_RunStep == 0x7f) {
        uint32_t card_id = effect->id;
        uint32_t side = effect->player;
        CALL(Event_AddLink, side, (spot2 & 0xffff0000) | card_id, spot2, (player1 << 8) | LINK_CONTROL_MARK);
        if (CALL(Monster_IgnoresSpells, player2, place2) == 0) {
            uint32_t to_place = place1;
            if (PLACE_OF(player1, place1)->card.id) {
                to_place = CALL(Field_FindFreeZone, player1);
            }
            if ((int32_t)to_place >= 0) {
                uint32_t side2 = effect->player;
                CALL(Place_MoveTo, side2, spot2, ((to_place & 0xff) << 8) | player1);
            }
        }
    } else if (Ask_RunStep == 0x80) {
        if (CALL(Effect_TargetIsThere, effect, 0, 0) != 0
            && CALL(Effect_TargetIsThere, effect, 1, 0) != 0) {
            uint32_t side = effect->player;
            if (player1 != side && player2 == side) {
                CALL(Place_DestroyBy, effect, player1, place1);
                return 0x7f;
            }
        }
    }
    return 0;
}

/* Beast of Gilfer: comes back from the graveyard as an equip card on the monster it names */
GAME_FN(0x58e580, CDECLCALL, uint16_t, Run_BeastOfGilfer, (Effect *effect)) {
    Effect *card = effect;
    uint32_t r, bit, zone, lo, hi;

    r = CALL(Grave_FindCopy, FIELD(uint8_t, card, 2) & 1, (FIELD(uint16_t, card, 4) >> 5) & 0xff);
    if ((int32_t)r < 0)
        return 0;

    bit = FIELD(uint8_t, card, 2) & 1;
    if (CALL(Field_FindFreeSpellZone, bit) == 0xffffffffu)
        return 0;

    /* the spot of target 0 comes back in effect */
    if (CALL(Effect_TargetIsThere, card, 0, &effect) == 0)
        return 0;
    lo = (uint32_t)(uintptr_t)effect & 0xff;
    hi = ((uint32_t)(uintptr_t)effect >> 8) & 0xff;

    if (CALL(Effect_IsTarget, card, lo, hi) == 0)
        return 0;

    bit = FIELD(uint8_t, card, 2) & 1;
    zone = CALL(Field_FindFreeSpellZone, bit);

    bit = FIELD(uint8_t, card, 2) & 1;
    r = (FIELD(uint16_t, card, 4) >> 5) & 0xff;
    CALL(Event_PutOnField, bit, PLACE_GRAVE, r, bit, zone, 1, 0);

    bit = FIELD(uint8_t, card, 2) & 1;
    CALL(Place_LinkEquip, FIELD(uint8_t, card, 2) & 1, bit | ((zone & 0xff) << 8), lo | (hi << 8));
    return 0;
}

/* Dark Jeroid: counts a mark down on the race 7 monster it targets */
GAME_FN(0x58e950, CDECLCALL, uint16_t, Run_DarkJeroid, (Effect *effect))
{
    uint32_t spot;
    if (effect->negated || !CALL(Effect_TargetIsThere, effect, 0, &spot)) return 0;
    uint32_t player = spot & 0xff, place = spot >> 8 & 0xff;
    Place *there = PLACE_OF(player, place);
    if (player == effect->player || !there->card.id || !there->face_up) return 0;
    if ((uint16_t)CALL(Monster_Race, player, place) != 7) return 0;
    uint32_t turns = effect->player == DUEL.phase.player ? 2 : 1;
    CALL(Event_AddLink, player, effect->id, TABLE_SPOT(player, place), effect->player << 8 | turns << 4 | LINK_MARK);
    return 0;
}

/* Des Gardius: summons The Mask of Remnants from the deck and equips it to the effect's target */
GAME_FN(0x58eae0, CDECLCALL, uint32_t, Run_DesGardius, (Effect *effect)) {
    uint32_t target = CALL(Effect_GetTarget, effect, 0);
    uint32_t state = Ask_RunStep;

    switch (state) {
    case 1: {
        uint32_t r = CALL(Event_Post, EVENT_OF(effect->player, EVENT_SHUFFLE_DECK), 1, 0, 0);
        return r & 0xffff0000u;
    }
    case 0x78: {
        uint32_t r = CALL(Deck_SendKindToGrave, effect->player, KIND_THE_MASK_OF_REMNANTS, 0, 0);
        return (r & 0xffff0000u) | 1u;
    }
    case 0x7d: {
        uint32_t r = CALL(Field_UpdateNegation);
        return (r & 0xffff0000u) | 1u;
    }
    case 0x7e: {
        uint32_t r = CALL(Place_LinkEquip, effect->player, TABLE_SPOT(effect->player, Ask_RunCount), target);
        return (r & 0xffff0000u) | 0x7du;
    }
    case 0x7f: {
        uint32_t zone = (uint8_t)CALL(Field_FindFreeSpellZone, effect->player);
        GAME_VAR(uint16_t, ADDR(Ask_RunStep)) = Ask_RunStep | (zone << 8);
        uint32_t r = CALL(Deck_SummonKind, effect->player, KIND_THE_MASK_OF_REMNANTS, zone);
        return (r & 0xffff0000u) | 0x7eu;
    }
    case 0x80: {
        uint32_t r = CALL(Deck_CountKind, effect->player, KIND_THE_MASK_OF_REMNANTS);
        if (r != 0) {
            uint32_t id = CALL(Card_FromKind, KIND_THE_MASK_OF_REMNANTS);
            r = CALL(Field_HasRoomForSpell, effect->player, id);
            if (r != 0) {
                r = CALL(Effect_TargetIsThere, effect, 0, 0);
                if (r != 0) {
                    r = CALL(Target_Equip, effect, target);
                    if (r != 0)
                        return (r & 0xffff0000u) | 0x7fu;
                }
            }
        }
        return (r & 0xffff0000u) | 0x78u;
    }
    }
    return state == 0 ? 0xffff0000u : 0u;
}

/* Sends the card back to its owner's deck and shuffles it. */
GAME_FN(0x58ecd0, CDECLCALL, uint16_t, Run_MaskOfRemnants, (Effect *effect))
{
    if (effect->negated) return 0;
    CALL(Place_ReturnToDeckBy, effect, effect->player, effect->place);
    send_message(effect->from << 15 | EVENT_SHUFFLE_DECK, 1, 0, 0);
    return 0;
}

GAME_FN(0x58eee0, CDECLCALL, uint16_t, Run_LimiterRemoval, (Effect *effect)) {
    uint32_t result;

    if (effect->negated)
        return 0;

    result = 0;
    for (uint32_t place = 0; place < 5; place++) {
        uint32_t player = effect->player;
        Place *spot = PLACE_OF(player, place);

        result = player;
        if (spot->card.id == 0 || !spot->face_up)
            continue;

        result = CALL(Monster_Race, effect->player, place);
        if ((uint16_t)result == 7) {
            uint32_t attack = CALL(Monster_Attack, effect->player, place);
            result = CALL(Place_AddLinkFrom, effect->player, ((int32_t)attack / 5) | 0x8000,
                          place << 8 | effect->player, LINK_STATS_MARK);
        }
    }
    return result & 0xffff0000;
}

/* Matter Transporter: banish its target and mark the player that the card comes back, unless it is a token */
GAME_FN(0x58f2d0, CDECLCALL, uint16_t, Run_MatterTransporter, (Effect *effect)) {
    if (effect->negated) return 0;
    if (CALL(Effect_TargetIsThere, effect, 0, 0) == 0) return 0;

    uint32_t target = CALL(Effect_GetTarget, effect, 0);
    uint32_t player = target & 0xff;
    uint32_t place = (target >> 8) & 0xff;
    if (CALL(Effect_GetsPastBigShieldGardna, effect, player, place) == 0) return 0;

    Place *spot = PLACE_OF(player, place);
    uint32_t word = spot->card.word;
    if (spot->card.id == 0) return word & 0xffff0000u;

    /* the mark's value keeps the card's serial number in the original's stack slot */
    *(uint32_t *)((uint8_t *)guest_frame() + 0x14) = Card_Serial(word);

    if (CALL(Place_BanishBy, effect, player, place, KIND_SILVER_FANG) == 0) return 0;

    uint32_t kind = CALL(Card_Kind, spot->card.id);
    uint32_t last;
    if ((uint16_t)kind < KIND_INSECT_MONSTER_TOKEN) {
        last = kind;
    } else {
        kind = CALL(Card_Kind, spot->card.id);
        if ((uint16_t)kind <= KIND_SLIME_TOKEN) return kind & 0xffff0000u;
        last = kind;
    }

    uint32_t result = CALL(Player_AddMark, effect->player,
                           (last & 0xffff0000u) | effect->id,
                           ((uint32_t)*(uint8_t *)((uint8_t *)guest_frame() + 0x14) << 8) | KIND_THE_SNAKE_HAIR);
    return result & 0xffff0000u;
}

GAME_FN(0x590640, CDECLCALL, uint16_t, Run_Bazoo, (Effect *effect)) {
    if (PLACE_OF(effect->player, effect->place)->card.id == effect->id) {
        CALL(Event_AddLink, effect->player, effect->id, TABLE_SPOT(effect->player, effect->place),
             ((effect->targets[0] & 0xff) << 8) | LINK_STATS_MARK | (1 << 4));
    }
    return 0;
}

/* Moves lasting spells tied to the target, or marks them to be destroyed. */
GAME_FN(0x590ba0, CDECLCALL, uint16_t, Run_CollectedPower, (Effect *effect, Effect *cause)) {
    if (effect->negated) return 0;
    if (CALL(Effect_TargetIsThere, effect, 0, 0) == 0) return 0;

    uint32_t target = CALL(Effect_GetTarget, effect, 0);
    uint32_t serial = TARGET_SERIAL(target);
    uint32_t spot = TARGET_PLAYER(target) | (TARGET_PLACE(target) << 4);
    uint8_t selector = Ask_RunStep;

    if (selector == 0x7e) {
        uint32_t combined = ((uint32_t)effect->targets[2] << 16) | effect->targets[1];
        CALL(Field_DestroyBy, effect, combined);
        CALL(Trigger_Release);
        return 0;
    }
    if (selector == 0x7f) {
        for (uint32_t player = 0; player < 2; player++) {
            uint32_t side = DUEL.phase.player ^ player;
            for (uint32_t j = 5; j < 10; j++) {
                Place *place = PLACE_OF(side, j);
                uint32_t kind = place->card.id;
                if (kind == 0) continue;
                if (CALL(Card_IsLasting, side, j, kind) == 0) continue;
                if ((int32_t)CALL(Place_FindLink, spot, serial, side, j) >= 0) continue;
                if (CALL(Place_EquipFits, side, j, spot, serial) == 0) {
                    effect->targets[1 + side] |= (uint16_t)(1u << j);
                } else if (!place->in_use) {
                    CALL(Place_MoveLinkTo, TABLE_SPOT(side, j), target);
                    return 0x7f;
                } else if (side == cause->player && j == cause->place) {
                    cause->targets[0] = effect->targets[0];
                }
            }
        }
        return 0x7e;
    }
    if (selector == 0x80) {
        effect->targets[1] = 0;
        effect->targets[2] = 0;
        CALL(Trigger_Hold);
        return 0x7f;
    }
    return 0;
}

/* Deal of Phantom: marks the target monster with how many monsters are in its owner's graveyard */
GAME_FN(0x591210, CDECLCALL, uint16_t, Run_DealOfPhantom, (Effect *effect)) {
    if (effect->negated) return 0;
    if (CALL(Effect_TargetIsThere, effect, 0, 0) == 0) return 0;

    uint32_t target = CALL(Effect_GetTarget, effect, 0);
    Place *place = PLACE_OF(target & 1, (target >> 8) & 0xff);
    if (!place->face_up) return 0;
    if (place->card.id == 0) return 0;

    uint32_t dead = CALL(Grave_CountMonsters, effect->player);
    uint32_t from = (dead & 0xffff0000) | effect->id;
    uint32_t link = ((dead & 0xff) << 8) | LINK_STATS_MARK;

    CALL(Event_AddLink, effect->player, from, target, link);
    return 0;
}
