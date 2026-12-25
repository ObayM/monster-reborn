/* Whether a card may be used now, by place and spell speed */
#include "../../types/duel.h"

/* how fast a spell or trap can answer: counter traps and quick-play spells go first */
GAME_FN(0x57e0c0, CDECLCALL, uint32_t, Card_SpellSpeed, (uint32_t card)) {
    CALL(Card_Kind, card);
    uint32_t type = CALL(Card_Type, card) & 0xffff;
    CALL(Card_Frame, card);
    uint32_t icon = CALL(Card_SpellIcon, card) & 0xffff;    /* 1 counter, 5 quick-play */

    if (type == TYPE_TRAP)
        return icon == 1 ? 3 : 2;
    if (type == TYPE_SPELL)
        return icon == 5 ? 2 : 1;

    uint32_t kind = CALL(Card_Kind, card) & 0xffff;
    if ((int32_t)kind > KIND_BREAKER_THE_MAGICAL_WARRIOR)
        return kind == KIND_ARCANA_FORCE_XIV_THE_TEMPERANCE ? 2 : 1;
    if (kind == KIND_BREAKER_THE_MAGICAL_WARRIOR || kind == KIND_KURIBOH)
        return 2;
    if ((int32_t)kind <= KIND_LABYRINTH_TANK)
        return 1;
    if ((int32_t)kind <= KIND_LEGENDARY_KNIGHT_HERMOS)
        return 2;
    return 1;
}

/* fills the effect with the card lying in a place, then asks if it can be used from there.
 * The index, part and cost flag naming its place on the chain are kept, by_other is set anew */
GAME_FN(0x57e160, CDECLCALL, uint32_t, Effect_CanUseAt, (Effect *effect, uint32_t user, uint32_t player, uint32_t place)) {
    Place *spot = PLACE_OF(player, place);
    uint16_t chain = effect->from;      /* bits 6 to 13 and the cost flag stay */

    effect->id = spot->card.id;
    effect->from = (uint16_t)((chain & 0xbfc0) | (player & 1) | (place & 0x1f) << 1 | (user != player) << 14);
    effect->serial = Card_Serial(spot->card.word);
    if (spot->face_up)
        return CALL(Effect_CanUseFaceUp, effect, 0);
    return CALL(Effect_CanUseSet, effect, 0);
}

/* fills the effect with a card in a player's hand, then asks if it can be used from there */
GAME_FN(0x57e220, CDECLCALL, uint32_t, Effect_CanUseInHand, (uint16_t *rec, uint32_t sel, int32_t base)) {
    uint32_t player = sel & 1;
    Card *card = &PLAYER_OF(sel)->hand[base];

    rec[0] = (uint16_t)(card->word & 0xfff);
    /* the place bits become PLACE_HAND, the player bit becomes the hand's owner */
    rec[1] = (uint16_t)(((rec[1] & 0xbfd6) ^ player) | (PLACE_HAND << 1));
    /* the card's serial number goes into the serial bits, the rest stays */
    rec[2] = (uint16_t)(((Card_Serial(card->word) << 5) ^ rec[2]) & 0x1fe0 ^ rec[2]);
    return CALL(Effect_CanUseSet, rec, 0);
}

/* whether the card lying at a place of the table could answer the cause, tried out in a made-up effect */
GAME_FN(0x57e2b0, CDECLCALL, uint32_t, Chain_CanUseAt,
        (Effect *cause, uint32_t user, uint32_t player, uint32_t place))
{
    const uint8_t *spot = (const uint8_t *)PLACE_OF(player, place);
    Effect trial;
    const uint16_t *cause_words = (const uint16_t *)cause;
    uint16_t *trial_value = (uint16_t *)&trial.value;

    uint16_t word = *(const uint16_t *)spot;
    uint16_t from = (uint16_t)(((user != player) << 13 | (place & 0x1f)) << 1 | (player & 1) | (cause->from & 0xfc0));

    trial.id = word & 0xfff;
    trial.from = from;
    trial.flags = (uint16_t)(Card_Serial(*(const uint32_t *)spot) << 5);
    trial.targets[0] = 0;
    trial.targets[1] = 0;
    trial.targets[2] = 0;
    trial.targets[3] = 0;
    trial.targets[4] = 0;
    trial_value[0] = cause_words[8];
    trial_value[1] = cause_words[9];

    if (spot[6] & 2)
        return CALL(Effect_CanUseFaceUp, &trial, cause);
    return CALL(Effect_CanUseSet, &trial, cause);
}

GAME_FN(0x57e3c0, CDECLCALL, uint32_t, Chain_CanUseInHand, (uint32_t arg1, uint32_t arg2, uint32_t arg3)) {
    uint32_t idx = arg3 + (arg2 & 1u) * 0x351u;
    uint32_t v = ((const uint32_t *)ADDR(Player_Hand))[idx];
    uint16_t loc[10] = {0};
    const uint8_t *p1 = (const uint8_t *)arg1;
    uint16_t c = (uint16_t)((arg2 & 1u) | 0x16u);
    uint16_t pword;
    uint16_t si;
    uint32_t top;
    uint32_t b12;

    loc[0] = (uint16_t)(v & 0xfffu);

    pword = *(const uint16_t *)(p1 + 2);
    si = (uint16_t)((pword ^ c) & 0xfc0u);
    loc[1] = (uint16_t)(c ^ si);

    top = (v >> 24) & 0x7fu;
    b12 = (v >> 12) & 1u;
    loc[2] = (uint16_t)(((b12 + top * 2u) << 5) & 0x1fe0u);

    loc[8] = *(const uint16_t *)(p1 + 0x10);
    loc[9] = *(const uint16_t *)(p1 + 0x12);

    return CALL(Effect_CanUseSet, &loc[0], arg1);
}

/* whether a face-up card's effect could be used now: it is allowed to, and the time is right
 * for what happened or for one of the triggers on hold */
GAME_FN(0x57e490, CDECLCALL, uint32_t, Effect_CanUseFaceUp, (uint16_t *p, uint32_t arg2)) {
    Effect *effect = (Effect *)p;

    if (((Duel_Seats ^ FIELD(uint8_t, effect, 2)) & 1) == 0)
        CALL(Hint_Set, 4);
    uint32_t id = effect->id;
    if (id == 0)
        return 0;

    effect->from = (effect->from & 0xdfff) | 0x1000;    /* its lasting effect */
    uint32_t player = effect->from & 1;
    uint32_t place = (effect->from >> 1) & 0x1f;
    if ((GAME_VAR(uint8_t, ADDR(Place_Flags) + place * sizeof(Place) + player * sizeof(Player)) & 2) == 0)    /* face up */
        return 0;
    uint32_t allowed = CALL(Card_HasFieldEffect, id);
    if (allowed == 0)
        return 0;
    if (FIELD(uint8_t, effect, 3) & 0x40) {
        allowed = CALL(Card_IsInSet, id);
        if (allowed == 0)
            return 0;
    }
    allowed = CALL(Card_IsMonster, (allowed & 0xffff0000u) | effect->id);    /* now: whether it is a monster */
    if (allowed != 0) {
        if ((FIELD(uint8_t, effect, 2) & 0x3e) >= 10)
            return 0;
    } else {
        if ((FIELD(uint8_t, effect, 2) & 0x3e) < 10)
            return 0;
        if (CALL(Player_HasMark, 0, KIND_COLD_WAVE) != 0) {
            uint16_t from = effect->from;
            uint16_t user = ((from >> 14) & 1) ^ (from & 1);
            if (user == (uint16_t)(Duel_Seats & 1))
                CALL(Hint_Set, 0x14);
        }
    }

    if ((Trigger_State & 0x7f00) == 0) {
        if (CALL(Effect_IsRightTime, effect, arg2) == 0)
            return 0;
        return CALL(Effect_CanUse, effect, arg2) != 0;
    }
    uint32_t i = 0;
    do {
        uint8_t kind = GAME_VAR(uint8_t, ADDR(Trigger_Kinds) + i) & 0x3f;
        uint32_t about = GAME_VAR(uint32_t, ADDR(Trigger_Places) + i * 4);
        effect->index = kind;
        FIELD(uint16_t, effect, 0x10) = about;
        FIELD(uint16_t, effect, 0x12) = GAME_VAR(uint32_t, ADDR(Trigger_Places) + i * 4) >> 16;
        if (CALL(Effect_IsRightTime, effect, arg2) != 0 && CALL(Effect_CanUse, effect, arg2) != 0)
            return 1;
        i++;
    } while ((int32_t)i < (int32_t)((Trigger_State >> 8) & 0x7f));
    return 0;
}

/* from the hand or a face-down place */
GAME_FN(0x57e650, CDECLCALL, uint32_t, Effect_CanUseSet, (Effect *effect, Effect *cause)) {
    uint32_t trigger;
    int32_t i;
    if (effect->id == 0) return 0;
    if ((((uint8_t)effect->from ^ Duel_Seats) & 1) == 0) {
        CALL(Hint_Set, 4);
    }
    effect->from = effect->from & 0xcfff;
    if (effect->from & 0x4000) return 0;
    if ((effect->from & 0x3e) == 0x16) {
        if (CALL(Card_IsMonster, (uint32_t)effect->id) != 0) {
            if (CALL(Card_HasHandEffect, (uint32_t)effect->id) == 0) return 0;
        } else {
            if (CALL(Field_HasRoomForSpell, (uint32_t)(effect->from & 1), (uint32_t)effect->id) == 0) return 0;
            if ((((uint8_t)effect->from ^ Duel_Phase) & 1) != 0) return 0;
            if ((uint16_t)CALL(Card_Type, (uint32_t)effect->id) != TYPE_SPELL) return 0;
            if (CALL(Field_CountActiveBoth, KIND_ANTI_SPELL_FRAGRANCE) != 0) return 0;
        }
    } else {
        uint32_t from, index, player, flags;
        if (CALL(Card_IsMonster, (uint32_t)effect->id) != 0) return 0;
        from = effect->from;
        if ((from & 0x3e) < 10) return 0;
        index = (from >> 1) & 0x1f;
        player = from & 1;
        flags = GAME_VAR(uint16_t, ADDR(Place_Flags) + index * 0x90 + player * 0xd44);
        if (flags & 2) return 0;
        if (!(flags & 0x400)) return 0;
    }
    if (CALL(Card_IsMonster, (uint32_t)effect->id) == 0) {
        if (CALL(Player_HasMark, 0, KIND_COLD_WAVE) != 0) {
            uint32_t from = effect->from;
            uint16_t owner = (uint16_t)(((from >> 14) & 1) ^ (from & 1));
            uint16_t viewer = (uint16_t)(Duel_Seats & 1);
            if (owner == viewer) CALL(Hint_Set, 0x14);
        }
    }
    if ((Trigger_State & 0x7f00) == 0) {
        if (CALL(Effect_IsRightTime, (uint32_t)effect, (uint32_t)cause) == 0) return 0;
        if (CALL(Effect_CanUse, (uint32_t)effect, (uint32_t)cause) == 0) return 0;
        return 1;
    }
    /* the card answers a trigger that is waiting: try each of them */
    i = 0;
    trigger = ADDR(Trigger_Places);
    for (;;) {
        uint32_t kind = GAME_VAR(uint8_t, ADDR(Trigger_Kinds) + i) & 0x3f;
        uint16_t *value = (uint16_t *)&effect->value;
        effect->from = (uint16_t)((kind << 6) | (effect->from & 0xf03f));
        value[0] = GAME_VAR(uint16_t, trigger);
        value[1] = (uint16_t)(GAME_VAR(uint32_t, trigger) >> 16);
        if (CALL(Effect_IsRightTime, (uint32_t)effect, (uint32_t)cause) != 0) {
            if (CALL(Effect_CanUse, (uint32_t)effect, (uint32_t)cause) != 0) return 1;
        }
        i++;
        trigger += 4;
        if (!(i < (int32_t)((Trigger_State >> 8) & 0x7f))) break;
    }
    return 0;
}

/* by spell speed and phase */
GAME_FN(0x57e880, CDECLCALL, uint32_t, Effect_IsRightTime, (Effect *effect, Effect *cause)) {
    uint32_t from = effect->from;
    uint32_t user = ((from >> 14) & 1) ^ (from & 1);    /* the player the effect works for */
    int32_t speed, cause_speed;
    uint32_t kind, phase;

    if (cause != NULL) {
        speed = (int32_t)CALL(Card_SpellSpeed, (uint32_t)effect->id);
        cause_speed = (int32_t)CALL(Card_SpellSpeed, (uint32_t)cause->id);
        if (speed < cause_speed) return 0;
        speed = (int32_t)CALL(Card_SpellSpeed, (uint32_t)effect->id);
        if (speed < 2) return 0;
        if (CALL(Place_IsInChain, from & 1, (from >> 1) & 0x1f) != 0) return 0;
        goto right_time;
    }

    speed = (int32_t)CALL(Card_SpellSpeed, (uint32_t)effect->id);
    if (speed >= 2) goto right_time;

    if ((effect->from & 0xfc0) != 0) {
        if (CALL(Card_IsMonster, (uint32_t)effect->id) == 0) goto wrong_time;
        if (((uint8_t)effect->from & 0x3e) == PLACE_HAND * 2) goto wrong_time;
    }

    kind = CALL(Card_Kind, (uint32_t)effect->id) & 0xffff;
    if ((int32_t)kind > KIND_CURSE_OF_FIEND) {
        if (kind == KIND_INSPECTION) goto right_time;
    } else {
        if (kind == KIND_CURSE_OF_FIEND || kind == KIND_BLAST_JUGGLER || kind == KIND_MILLA_THE_TEMPORAL_MAGICIAN) goto right_time;
    }

    phase = GAME_VAR(uint16_t, ADDR(Duel_Phase));
    if ((phase & 1) != user) goto wrong_time;
    phase &= 0xe;                      /* bits 1 to 3 are the phase, times two */
    if (phase == PHASE_MAIN1 * 2 || phase == PHASE_MAIN2 * 2) goto right_time;

wrong_time:
    if (user != (GAME_VAR(uint32_t, ADDR(Duel_Seats)) & 1)) return 0;
    CALL(Hint_Set, 0x16);
    return 0;

right_time:
    /* during a fight only a card set for this moment works */
    if ((GAME_VAR(uint8_t, ADDR(Duel_Flags)) & 1) != 0) {
        if (CALL(Card_CheckIdSet, (uint32_t)effect->id, (from >> 6) & 0x3f) == 0) {
            if (user == (GAME_VAR(uint32_t, ADDR(Duel_Seats)) & 1)) {
                CALL(Hint_Set, 0x15);
            }
            return 0;
        }
    }
    return 1;
}

/* is one of the player's cards in this place on the chain, or waiting to be chained there.
 * Spell and field cards only count while the card itself is used, not for its lasting effect */
GAME_FN(0x57ea00, CDECLCALL, uint32_t, Place_IsInChain, (uint32_t player, int32_t place)) {
    /* spell and field cards only count while the card itself is used, not for its lasting effect */
    int32_t itself_only = (place >= PLACE_SPELL && place <= PLACE_FIELD) ? 1 : 0;

    int32_t count = (int32_t)Chain_Count;
    for (int32_t i = 0; i < count; i++) {
        uint16_t from = *(uint16_t *)(ADDR(Chain_LinkFrom) + i * 0x14);
        if (((uint32_t)(from & 1) == player) &&
            ((uint32_t)((from >> 1) & 0x1f) == (uint32_t)place)) {
            if (!itself_only || (from & 0x3000) == 0) {
                return 1;
            }
        }
    }

    count = (int32_t)Waiting_Count;
    for (int32_t i = 0; i < count; i++) {
        uint16_t from = *(uint16_t *)(ADDR(Waiting_From) + i * 0x14);
        if (((uint32_t)(from & 1) == player) &&
            ((uint32_t)((from >> 1) & 0x1f) == (uint32_t)place)) {
            if (!itself_only || (from & 0x3000) == 0) {
                return 1;
            }
        }
    }

    return 0;
}

/* nothing forbids it, its price can be paid and its own condition holds */
GAME_FN(0x57eac0, CDECLCALL, uint32_t, Effect_CanUse, (Effect *effect, Effect *cause)) {
    uint32_t user = effect->by_other ^ effect->player;
    int from_hand = effect->place == PLACE_HAND;
    uint32_t kind = CALL(Card_Kind, effect->id) & 0xffff;

    if (kind != KIND_RED_EYES_B_DRAGON && kind != KIND_ZOA &&
        CALL(Card_IsProhibited, effect->id, effect->serial) != 0) {
        if (user == SEATS.viewer)
            CALL(Hint_Set, 0x10);
        return 0;
    }

    if (((CALL(Card_Type, effect->id) & 0xffff) == TYPE_TRAP && CALL(Field_CountActiveBoth, KIND_JINZO) != 0) ||
        (CALL(Card_HasFlipEffect, effect->id, -1) != 0 && CALL(Field_CountActiveBoth, KIND_HARPIE_LADY_2) != 0)) {
        if (user == SEATS.viewer)
            CALL(Hint_Set, 0x14);
        return 0;
    }

    if (cause) {
        int32_t speed = (int32_t)CALL(Card_SpellSpeed, effect->id);
        int32_t cause_speed = (int32_t)CALL(Card_SpellSpeed, cause->id);
        if (speed < cause_speed)
            return 0;
    }

    int32_t cost = (int32_t)CALL(Card_LifeCost, user, effect->id);
    if (from_hand)
        cost += (int32_t)CALL(Field_CountActiveBoth, KIND_CHAIN_ENERGY) * 500;

    if ((int32_t)PLAYER_OF(user)->life <= cost) {
        if (user == SEATS.viewer)
            CALL(Hint_Set, 0x17);
        return 0;
    }

    return CALL(Effect_CanActivate, effect, cause, from_hand);
}

GAME_FN(0x57ec70, CDECLCALL, uint32_t, Place_CanUseFaceUp, (uint32_t player, uint32_t place, uint32_t card)) {
    uint16_t answer[10] = {0};

    answer[0] = (uint16_t)card;
    answer[1] = (uint16_t)((player & 1 | (place & 0x1f) << 1) & 0xf03f);
    answer[2] = (uint16_t)(Card_Serial(PLACE_OF(player, place)->card.word) << 5 & 0x1fe0);
    return CALL(Effect_CanUseFaceUp, answer, 0);
}

GAME_FN(0x57ed20, CDECLCALL, uint32_t, Place_CanUseSet, (uint32_t player, uint32_t place, uint32_t card)) {
    uint16_t answer[10] = {0};

    answer[0] = (uint16_t)card;
    answer[1] = (uint16_t)((player & 1) | (place & 0x1f) << 1);
    answer[2] = (uint16_t)(Card_Serial(PLACE_OF(player, place)->card.word) << 5 & 0x1fe0);
    return CALL(Effect_CanUseSet, answer, 0);
}

/* can the hand card be used from where it lies: builds the Effect for Effect_CanUseSet word by word */
GAME_FN(0x57edd0, CDECLCALL, uint32_t, Hand_CanUseCard, (uint32_t player, int32_t hand_index, uint32_t id))
{
    uint16_t request[10];   /* an Effect, laid out as words */
    uint32_t who = player & 1;
    uint32_t word;
    uint32_t serial;
    int i;

    request[0] = (uint16_t)id;
    for (i = 3; i < 10; i++) request[i] = 0;
    request[1] = (uint16_t)(0x16 | who);    /* from: PLACE_HAND, the player in its low bit */
    word = GAME_VAR(uint32_t, ADDR(Player_Hand) + ((uint32_t)hand_index + who * 0x351) * 4);
    serial = Card_Serial(word);
    request[2] = (uint16_t)(serial << 5);   /* flags: the card's serial number */
    return CALL(Effect_CanUseSet, (uint32_t)request, 0);
}

/* whether an effect may be put on the chain: a lasting effect of a negated card on the table can't */
GAME_FN(0x57ee80, CDECLCALL, uint32_t, Effect_CanQueue, (uint32_t desc, uint32_t serial, uint32_t value)) {
    uint16_t effect[10];    /* an Effect filled in word by word: id, from, flags, targets[5], value */
    uint16_t from;          /* the from word: player, place, index, part, by_other */
    uint32_t place, player;

    effect[3] = 0;          /* targets */
    effect[4] = 0;
    effect[5] = 0;
    effect[6] = 0;
    effect[7] = 0;
    effect[0] = desc;       /* id */
    from = (uint16_t)(((((desc >> 24 & 1) << 2 | (desc >> 21 & 3)) << 6 | (desc >> 25 & 0x3f)) << 5 | (desc >> 16 & 0x1f)) << 1);
    from = (uint16_t)(from | (desc >> 31 & 1));
    effect[1] = from;
    effect[2] = (uint16_t)((serial & 0xff) << 5);   /* flags.serial */
    effect[8] = value;
    effect[9] = value >> 16;

    if ((from & 0x3000) == 0x1000 && (from & 0x3e) <= 0x14) {   /* part 1, a place on the table */
        place = (from >> 1) & 0x1f;
        player = from & 1;
        if ((GAME_VAR(uint8_t, ADDR(Place_State) + place * 0x90 + player * 0xd44) & (1 << PLACE_FLAG_NEGATED)) != 0)
            return 0;
    }
    return CALL(Effect_CanUse, (uint32_t)(uintptr_t)effect, 0);
}

/* whether the player has a card that could still go on the chain: on the table always, in the hand only on their turn */
GAME_FN(0x57ef90, CDECLCALL, uint32_t, Player_HasChainable, (Effect *cause, uint32_t player)) {
    Effect effect = {0};
    CALL(MemCopy, &effect, cause, sizeof(Effect));
    effect.player = player & 1;

    Player *self = PLAYER_OF(player);

    /* the monster and spell places */
    for (uint32_t place = 0; place < PLACE_FIELD; place++) {
        Place *spot = &self->places[place];
        if (spot->card.id == 0) continue;
        effect.place = place;
        effect.id = spot->card.id;
        effect.serial = Card_Serial(spot->card.word);
        uint32_t can;
        if (spot->face_up) can = CALL(Effect_CanUseFaceUp, &effect, cause);
        else can = CALL(Effect_CanUseSet, &effect, cause);
        if (can) return 1;
    }

    /* from the hand only on the player's own turn */
    if (player != (Duel_Phase & 1)) return 0;

    for (uint32_t i = 0; i < self->hand_count; i++) {
        effect.place = PLACE_HAND;
        effect.id = self->hand[i].id;
        effect.serial = Card_Serial(self->hand[i].word);
        if (CALL(Effect_CanUseSet, &effect, cause)) return 1;
    }
    return 0;
}

/* that many cards besides one, to discard */
GAME_FN(0x57f130, CDECLCALL, uint32_t, Hand_HasEnough,
        (uint32_t player, int32_t remaining, uint32_t target, uint32_t monsters_only, uint32_t spells_only))
{
    Player *hand_owner = PLAYER_OF(player);
    /* while Anti Spell Fragrance is active, spells can't be discarded */
    uint32_t spells_locked = (int32_t)CALL(Field_CountActiveBoth, KIND_ANTI_SPELL_FRAGRANCE) > 0;

    for (uint32_t i = 0; i < hand_owner->hand_count; i++) {
        Card *card = &hand_owner->hand[i];
        uint32_t kind = card->id;
        uint32_t counts = kind > 0;

        if (kind == target) {
            counts = 0;
            target = 0;
        }
        if (monsters_only != 0 && CALL(Card_IsMonster, kind) == 0) counts = 0;
        if (spells_only != 0 && (uint16_t)CALL(Card_Type, kind) != TYPE_SPELL) counts = 0;
        if (spells_locked != 0 && (uint16_t)CALL(Card_Type, kind) == TYPE_SPELL) counts = 0;
        if (CALL(Hand_IsParasite, player, &card->word) == 0 && counts != 0) remaining--;
    }
    return remaining <= 0;
}
