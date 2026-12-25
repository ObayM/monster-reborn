/* Effects that return, banish or move cards elsewhere */
#include "../../types/battle.h"
#include "../../cards.h"

/* shuffles the deck, then brings a card from the graveyard into it, one step per call */
GAME_FN(0x584440, CDECLCALL, uint32_t, Run_GraveIntoDeck, (Effect *effect)) {
    uint32_t step = Ask_RunStep;

    switch (step) {
    case 0x7e:
        return CALL(Event_Post, EVENT_OF(effect->player, EVENT_SHUFFLE_DECK), 1, 0, 0) & 0xffff0000u;
    case 0x7f:
        return (CALL(Event_Post, EVENT_OF(effect->player, EVENT_GRAVE_INTO_DECK), 1, 0, 0) & 0xffff0000u) | 0x7e;
    case 0x80:
        return 0x7f;
    default:
        return (step - 0x80) & 0xffff0000u;
    }
}

/* Returns the card named by the effect's serial number from the graveyard to the top of the deck */
GAME_FN(0x585ae0, CDECLCALL, uint32_t, Run_WingedSageFalcos, (Effect *effect)) {
    return CALL(Grave_ToDeck, effect->player, effect->serial, 1) & 0xffff0000u;
}

/* Puts the effect's first target back into its owner's hand. */
GAME_FN(0x585d50, CDECLCALL, uint16_t, Run_ReturnTargetToHand, (Effect *effect)) {
    uint32_t target = (uint32_t)effect;
    if (effect->negated || !CALL(Effect_TargetIsThere, effect, 0, &target))
        return 0;
    uint32_t player = target & 0xff;
    uint32_t place = target >> 8 & 0xff;
    if (PLACE_OF(player, place)->card.id != 0)
        CALL(Place_ReturnToHandBy, effect, player, place);
    return 0;
}

/* Penguin Soldier: returns up to two of its targets to their owners' hands */
GAME_FN(0x5861f0, CDECLCALL, uint16_t, Run_PenguinSoldier, (Effect *effect))
{
    /* the target lookup writes its result into the argument slot, so the effect is kept in a copy */
    Effect *self = effect;
    uint32_t flags = self->flags;    /* 0x4: negated, 0xe000: how many targets were picked */

    if ((flags & 0x4) != 0)
        return 0;

    uint32_t mask = 0;
    if ((flags & 0xe000) != 0) {
        uint32_t *spot_out = (uint32_t *)&effect;
        int32_t target = 0;
        do {
            if (target >= 2)
                break;
            if (CALL(Effect_TargetIsThere, self, target, spot_out) != 0) {
                uint32_t spot = *spot_out;
                /* one bit per target: 16 * its player + its place */
                uint32_t bit = (((spot >> 8) & 0xff) + (spot << 4)) & 0x1f;
                mask |= 1u << bit;
            }
            target++;
        } while (target < (int32_t)(self->flags >> 13));
    }

    CALL(Field_ReturnToHandBy, self, mask);
    return 0;
}

/* Banishes one card from the graveyard or a target and advances Ask_RunStep; returns 0x7f on success. */
GAME_FN(0x588830, CDECLCALL, uint16_t, Run_BanishFromGrave, (Effect *effect)) {
    uint32_t gate = CALL(Player_HasMark, effect->player, KIND_SPIRIT_ELIMINATION);
    if (effect->negated) {
        return 0;
    }

    if (CALL(Player_CanBanishGrave, effect->player) == 0) {
        return 0;
    }

    uint16_t *ask_step = &GAME_VAR(uint16_t, ADDR(Ask_RunStep));
    uint16_t cursor;
    switch (Ask_RunStep) {
    case 0x7f:
        cursor = *ask_step;
        break;
    case 0x80:
        cursor = *ask_step & 0xff;
        *ask_step = cursor;
        break;
    default:
        return 0;
    }

    if ((cursor & 0xff00) >= ((uint32_t)effect->target_count << 8)) {
        return 0;
    }

    if (gate != 0) {
        uint32_t target = (uint32_t)(uintptr_t)effect;
        if (CALL(Effect_TargetIsThere, effect, (uint32_t)(cursor >> 8), &target) != 0) {
            CALL(Place_BanishBy, effect, target & 0xff, (target >> 8) & 0xff, 0);
        }
    } else {
        uint32_t index = (uint32_t)effect->target_count - (uint32_t)(cursor >> 8) - 1u;
        uint32_t found = CALL(Card_FindLocation, effect->targets[index]);
        if (((found >> 8) & 0xff) == PLACE_GRAVE) {
            Card *card = (Card *)(uintptr_t)CALL(Card_At, found & 0xff, PLACE_GRAVE, found >> 16);
            uint32_t owner = card->owner;
            CALL(Grave_Banish, owner, card, effect->player != owner);
        }
    }

    uint16_t g = *ask_step;
    *ask_step = (uint16_t)(((g & 0xff00) + 0x100) ^ (g & 0xff));
    return 0x7f;
}

/* the monsters Monster Reborn brought back go to the graveyard */
GAME_FN(0x589160, CDECLCALL, uint16_t, Run_CallOfTheDark, (Effect *effect)) {
    if (effect->negated || PLACE_OF(effect->player, effect->place)->card.id != effect->id) return 0;
    for (uint32_t n = 0; n < 2; n++) {
        uint32_t player = TURN_OF ^ n;
        for (uint32_t place = 0; place < 5; place++)
            if (CALL(Place_HasMark, player, place, 0x3f0))
                CALL(Place_SendToGraveBy, effect, player, place);
    }
    return 0;
}

/* Giant Trunade: every spell and trap on the field goes back to the hand, the card itself excepted */
GAME_FN(0x589e60, CDECLCALL, uint16_t, Run_GiantTrunade, (Effect *effect)) {
    if (effect->negated) {
        return 0;
    }
    if (Ask_RunStep != 0x80) {
        return 0;
    }

    uint32_t zone = effect->player * 16 + effect->place;
    uint32_t mask = 0x07e007e0u ^ 1u << (zone & 31);    /* the spell and trap zones of both players */

    uint32_t result = CALL(Field_ReturnToHandBy, effect, mask);
    return (result & 0xffff0000u) | 0x7f;
}

/* targets[0] and [1] count the monsters each player got back, targets[2] and [3] are the places summoned into */
#define RETURNED(player) (effect->targets[player])
#define FILLED(player) (effect->targets[(player) + 2])
#define HAND_COUNT(player) GAME_VAR(uint8_t, ADDR(Player_HandCount) + (player) * sizeof(Player))

/* Ask_RunStep and Ask_RunCount as one word */
#define RUN_WORD GAME_VAR(uint16_t, ADDR(Ask_RunStep))

/* Major Riot: return the monsters to hand, then give each player summons for what came back. */
GAME_FN(0x58bb10, CDECLCALL, uint16_t, Run_MajorRiot, (Effect *effect)) {
    uint16_t word = RUN_WORD;
    uint32_t player = (uint32_t)(Duel_Phase & 1) ^ (uint32_t)(word >> 8);     /* the turn player first */

    switch (word & 0xff) {
    case 0x77:      /* shuffle what was set */
        for (uint32_t i = 0; i < 2; i++) {
            uint32_t side = (uint32_t)(Duel_Phase & 1) ^ i;
            CALL(Field_ShuffleSetMonsters, side, FILLED(side));
        }
        CALL(Trigger_Release);
        break;

    case 0x78: {    /* on to the other player */
        uint32_t shown = CALL(Player_HandIsShown, player);
        CALL(Player_ChangeFlag, player, PLAYER_FLAG_HAND_OPEN, shown);

        uint16_t old = RUN_WORD;
        uint16_t next = ((old & 0xff00u) + 0x100u) ^ (old & 0xffu);
        RUN_WORD = next;
        return ((next & 0xff00u) < 0x200u ? 7u : 0u) + 0x77u;
    }

    case 0x7b: {    /* summon the card that was picked */
        uint32_t index = Question_Result;
        uint32_t card = ADDR(Player_Hand) + (index + (player & 1) * (sizeof(Player) / 4)) * 4;
        CALL(Summon_Special, player, card, 0, 1, 0, PLACE_HAND, index);

        uint8_t zone = (uint8_t)CALL(Field_FindFreeZone, player);
        uint16_t zones = FILLED(player);
        FILLED(player) = zones | (uint16_t)(1u << (zone & 0x1fu));

        uint16_t remaining = RETURNED(player);
        RETURNED(player) = remaining - 1;
        return (RETURNED(player) != 0 ? 4u : 0u) + 0x78u;
    }

    case 0x7c:
        CALL(Question_HandCard, player, effect->id);
        return 0x7b;

    case 0x7d:
        CALL(Question_YesNo, player, KIND_MAJOR_RIOT);
        return 0x7c;

    case 0x7e:      /* how many of them can this player summon back */
        if (RETURNED(player) != 0) {
            uint32_t owner = player & 1;
            uint32_t choices = 0;
            for (int32_t i = 0; i < HAND_COUNT(owner); i++) {
                uint16_t id = GAME_VAR(uint16_t, ADDR(Player_Hand) + owner * sizeof(Player) + i * 4) & 0xfff;
                int32_t monster = (int32_t)CALL(Card_IsMonster, id);
                if (monster != 0) {
                    uint16_t level = (uint16_t)CALL(Card_Level, id);
                    if (level < 5) {
                        /* a bit for each player who may summon */
                        uint32_t may_summon = GAME_VAR(uint8_t, ADDR(Ask_CostStep));
                        if (((may_summon >> (player & 0x1fu)) & 1) != 0) {
                            monster = (int32_t)CALL(Card_IsSpecialSummonOnly, id);
                            if (monster == 0)
                                choices++;
                        }
                    }
                }
            }

            uint32_t count = choices;
            int32_t free_zones = (int32_t)CALL(Field_CountFreeZones, player);
            if (free_zones <= (int32_t)count)
                count = CALL(Field_CountFreeZones, player);

            CALL(Player_ChangeFlag, player, PLAYER_FLAG_HAND_OPEN, 1);
            CALL(Player_ChangeFlag, player, PLAYER_FLAG_SHUFFLE_HAND, 1);

            uint32_t seats = GAME_VAR(uint32_t, ADDR(Duel_Seats));
            if (((((seats >> 1) & 3) >> (player & 0x1fu)) & 1) != 0)      /* the computer plays this one */
                CALL(Event_Post, EVENT_OF(player, EVENT_WAIT), 0x3c, 0, 0);

            uint32_t limited = RETURNED(player);
            uint16_t current = RETURNED(player);
            if ((int32_t)count < current)
                limited = count;
            RETURNED(player) = limited;

            if ((uint16_t)limited != 0)
                return 0x7d;
        }
        return 0x78;

    case 0x7f: {    /* note who may summon at all, in the byte after Ask_CostStep's */
        RUN_WORD &= 0xff;

        uint8_t can_summon0 = (uint8_t)CALL(Player_CanSpecialSummon, 0);
        uint16_t can_summon1 = (uint16_t)CALL(Player_CanSpecialSummon, 1);

        uint8_t low = GAME_VAR(uint8_t, ADDR(Ask_CostStep));
        uint16_t cost = Ask_CostStep;
        uint16_t high = GAME_VAR(uint16_t, ADDR(Ask_TargetStep));

        uint16_t packed = ((uint16_t)(can_summon0 ^ low) ^ cost) | (uint16_t)((can_summon1 & 0x7f) << 1);
        GAME_VAR(uint32_t, ADDR(Ask_CostStep)) = ((uint32_t)high << 16) | packed;

        CALL(Trigger_Hold);
        return 0x7e;
    }

    case 0x80:      /* every monster goes back to its hand, count the real ones for their owners */
        if ((FIELD(uint8_t, effect, 4) & 4) == 0) {     /* not negated */
            FIELD(uint16_t, effect, 8) = 0;
            FIELD(uint16_t, effect, 6) = 0;
            FIELD(uint16_t, effect, 12) = 0;
            FIELD(uint16_t, effect, 10) = 0;

            uint32_t returned = CALL(Field_ReturnToHandBy, effect, 0x1f001f);
            for (uint32_t side = 0; side < 2; side++) {
                int32_t offset = 0;
                int32_t bit = side << 4;
                do {
                    if ((returned & (1u << (bit & 0x1f))) != 0) {
                        uint32_t card = ADDR(Place_Card) + (side & 1) * sizeof(Player) + offset;
                        uint32_t id = GAME_VAR(uint32_t, card) & 0xfff;
                        int32_t monster = (int32_t)CALL(Card_IsMonster, id);
                        if (monster != 0) {
                            uint16_t kind = (uint16_t)CALL(Card_Kind, id);
                            int32_t countable;
                            if (kind < KIND_INSECT_MONSTER_TOKEN) {
                                countable = 1;
                            } else {
                                kind = (uint16_t)CALL(Card_Kind, id);
                                countable = kind > KIND_SLIME_TOKEN;
                            }

                            if (countable) {
                                int32_t fusion = (int32_t)CALL(Card_IsFusion, id);
                                if (fusion == 0) {
                                    uint32_t owner = (GAME_VAR(uint32_t, card) >> 12) & 1;
                                    RETURNED(owner)++;
                                }
                            }
                        }
                    }

                    offset += sizeof(Place);
                    bit += 1;
                } while (offset < 5 * (int32_t)sizeof(Place));
            }
            return 0x7f;
        }
        break;
    }

    return 0;
}

/* advances a small state machine (states 0x7a..0x80) and returns the next state code */
typedef struct NoblemanCard NoblemanCard;

struct NoblemanCard {
    uint16_t id;         /* 0x00 */
    uint16_t flags;      /* 0x02 */
    uint8_t mode;        /* 0x04 */
    uint8_t reserved[3]; /* 0x05 */
    uint16_t value;      /* 0x08 */
};
_Static_assert(offsetof(NoblemanCard, id) == 0x00 && offsetof(NoblemanCard, flags) == 0x02 &&
               offsetof(NoblemanCard, mode) == 0x04 && offsetof(NoblemanCard, value) == 0x08, "NoblemanCard");

GAME_FN(0x58c080, CDECLCALL, uint16_t, Run_Nobleman, (NoblemanCard *obj)) {
    if ((obj->mode & 4) != 0) return 0;
    switch (Ask_RunStep) {
    case 0x7a:
        CALL(Event_Post, 0x60 | (((obj->flags & 1) == 0) ? 0x8000 : 0), 1, 0, 0);
        return 1;
    case 0x7b:
        CALL(Event_Post, 0x60 | ((uint32_t)(obj->flags & 1) << 15), 1, 0, 0);
        return 0x7a;
    case 0x7c:
        CALL(Question_ViewOpponentsDeck, 1 - (uint32_t)(obj->flags & 1));
        return 0x7b;
    case 0x7d:
        CALL(Question_ViewOpponentsDeck, (uint32_t)(obj->flags & 1));
        return 0x7c;
    case 0x7e: {
        uint32_t r = CALL(Card_Kind, (uint32_t)obj->value);
        CALL(Deck_BanishKind, 1 - (uint32_t)(obj->flags & 1), r, 1, 1);
        return 0x7d;
    }
    case 0x7f: {
        uint32_t r = CALL(Card_Kind, (uint32_t)obj->value);
        CALL(Deck_BanishKind, (uint32_t)(obj->flags & 1), r, 1, 0);
        return 0x7e;
    }
    case 0x80: {
        uint32_t val, id, b, off, esi, ebx, out;
        NoblemanCard *card = obj;
        if (CALL(Effect_TargetIsThere, card, 0, &obj) == 0) return 0;   /* the argument's slot gets the result */
        out = (uint32_t)obj;
        esi = out & 0xff;
        ebx = (out >> 8) & 0xff;
        off = 0xd44u * (esi & 1) + 0x90u * ebx;
        if ((*(uint32_t *)(ADDR(Place_Card) + off) & 0xfff) == 0) return 0;
        if ((*(uint8_t *)(ADDR(Place_Flags) + off) & 2) != 0) return 0;
        if (CALL(Effect_GetsPastBigShieldGardna, card, esi, ebx) == 0) return 0;
        val = *(uint16_t *)(ADDR(Place_Card) + off) & 0xfff;
        card->value = (uint16_t)val;
        CALL(Place_TurnOverBy, card, esi, ebx, 0);
        CALL(Event_ShowFlip, esi, val);
        CALL(Place_BanishBy, card, esi, ebx, 0);
        id = CALL(Card_Kind, (uint32_t)card->id) & 0xffff;
        if (id == 0x485) {
            b = CALL(Card_Type, val);
            if ((uint16_t)b < 0x15 && CALL(Card_HasFlipEffect, val, 0xffffffffu) != 0)
                return 0x7f;
            return 0;
        }
        if (id == 0x486) {
            b = CALL(Card_Type, val);
            return ((uint16_t)(b - 0x15) == 0) ? 0x7f : 0;
        }
        return 0;
    }
    default:
        return 0;
    }
}

/* Switches every monster of the other player to the other position */
GAME_FN(0x58c890, CDECLCALL, uint16_t, Run_WindstormOfEtaqua, (Effect *effect))
{
    if (effect->negated) return 0;
    uint32_t spared = CALL(Field_CountActiveBoth, KIND_DRAGON_CAPTURE_JAR);
    for (uint32_t place = 0; place < 5; place++) {
        uint32_t other = 1 - effect->player;
        Place *there = PLACE_OF(other, place);
        if (!there->card.id || !there->face_up) continue;
        if (spared && there->defense && (uint16_t)CALL(Monster_Race, other, place) == 1) continue;
        CALL(Effect_SwitchPosition, effect, 1 - effect->player, place, 0, 0);
    }
    return 0;
}

/* DD Warrior Lady: after the fight both she and the monster she battled are sent away. */
GAME_FN(0x58cc00, CDECLCALL, uint32_t, Run_DDWarriorLady, (Effect *effect)) {
    uint32_t result = 0;

    for (uint32_t side = 0; side < 2; side++) {
        Fighter *fighter = &BATTLE.fighters[DUEL.phase.player ^ side];

        if (fighter->is_destroyed) {
            result = CALL(Fighter_BanishBy, effect, side, 0);
        } else {
            uint32_t player = fighter->player;
            uint32_t place = fighter->place;
            uint32_t serial = fighter->serial;

            if (Card_Serial(PLACE_OF(player, place)->card.word) == serial)
                result = CALL(Place_BanishBy, effect, player, place, 0);
            else
                result = serial;
        }
    }

    return result & 0xffff0000;
}

/* Chain Destruction: every card with the same name as the target is destroyed out of the deck,
 * the fusion pile and the hand, then the deck is shuffled */
GAME_FN(0x58cfd0, CDECLCALL, uint16_t, Run_ChainDestruction, (Effect *effect)) {
    uint32_t target = CALL(Effect_GetTarget, effect, 0) & 0xff;
    uint32_t name = effect->targets[1];

    if (effect->negated)
        return 0;

    uint32_t part = Ask_RunStep - 0x7d;
    if (part > 3)
        return 0;

    switch (part) {
    case 0:
        if (CALL(Card_IsFusion, name) == 0) {
            /* EVENT_OF(target, EVENT_WAIT / EVENT_SHUFFLE_DECK) */
            uint32_t flag = target != 0 ? 0x8000u : 0u;
            CALL(Event_Post, (flag & 0xffffff00u) | EVENT_WAIT, 10, 0, 0);
            CALL(Event_Post, flag | EVENT_SHUFFLE_DECK, 0, 0, 0);
        }
        return 0x78;

    case 1: {
        /* the piles are scanned from the top down, so destroying a card keeps the indices below valid */
        uint32_t owner = target & 1;
        /* the word over Player_HandCount ends in deck_count */
        int32_t index = (int32_t)(*(const uint16_t *)(ADDR(Player_HandCount) + owner * 0xd44u) >> 8) - 1;
        if (index >= 0) {
            uint8_t *card = (uint8_t *)(ADDR(Player_Deck) + owner * 0xd44u + (uint32_t)index * 4u);
            do {
                if (CALL(Card_SameName, *(const uint16_t *)card & 0xfff, name) != 0)
                    CALL(Deck_DestroyCard, target, index, target != (FIELD(uint8_t, effect, 2) & 1));
                index--;
                card -= 4;
            } while (index >= 0);
        }

        /* the word over Player_GraveCount ends in fusion_count */
        index = (int32_t)(*(const uint16_t *)(ADDR(Player_GraveCount) + owner * 0xd44u) >> 8) - 1;
        if (index >= 0) {
            uint8_t *card = (uint8_t *)(ADDR(Player_Fusion) + owner * 0xd44u + (uint32_t)index * 4u);
            do {
                if (CALL(Card_SameName, *(const uint16_t *)card & 0xfff, name) != 0)
                    CALL(Fusion_DestroyCard, target, index, target != (FIELD(uint8_t, effect, 2) & 1));
                index--;
                card -= 4;
            } while (index >= 0);
        }
        return 0x7d;
    }

    default: {
        uint32_t owner = target & 1;
        int32_t index = (int32_t)*(const uint8_t *)(ADDR(Player_HandCount) + owner * 0xd44u) - 1;
        if (index >= 0) {
            uint8_t *card = (uint8_t *)(ADDR(Player_Hand) + owner * 0xd44u + (uint32_t)index * 4u);
            do {
                if (CALL(Card_SameName, *(const uint16_t *)card & 0xfff, name) != 0) {
                    uint32_t on_table = CALL(Card_At, target, PLACE_HAND, index);
                    CALL(Hand_DestroyCard, target, index, on_table, target != (FIELD(uint8_t, effect, 2) & 1));
                }
                index--;
                card -= 4;
            } while (index >= 0);
        }
        return 0x7e;
    }
    }
}

/* a card being played: which card it is, where it lies, and how far its effect has got */
typedef struct CardRec CardRec;

struct CardRec {
    uint16_t id;                /* 0x00 */
    union {
        uint16_t at;            /* 0x02  player in bit 0, place in bits 1 to 5 */
        struct {
            uint16_t player : 1;
            uint16_t place : 5;
            uint16_t index : 6;
        };
    };
    uint8_t flags;              /* 0x04 */
    uint8_t pad05[11];
    union {
        uint16_t zone;          /* 0x10 */
        struct {
            uint16_t serial : 8;    /* which copy of the card */
            uint16_t side : 1;      /* which player's table half */
            uint16_t slot : 4;
        };
    };
};
_Static_assert(offsetof(CardRec, flags) == 0x04 && offsetof(CardRec, zone) == 0x10, "CardRec");

/* Sends the attacking monster back to its owner's hand */
GAME_FN(0x58d5e0, CDECLCALL, uint16_t, Run_WallOfIllusion, (CardRec *card)) {
    Fighter *attacker = &BATTLE.fighters[DUEL.phase.player];
    if (attacker->is_destroyed)
        return 0;
    if (Card_Serial(PLACE_OF(attacker->player, attacker->place)->card.word) == attacker->serial)
        CALL(Place_ReturnToHandBy, card, attacker->player, attacker->place);
    return 0;
}

/* returns the monster it was used on to the deck, then its owner draws cards */
GAME_FN(0x58ef90, CDECLCALL, uint16_t, Run_MonsterRecovery, (Effect *effect)) {
    if (effect->negated)
        return 0;

    uint16_t state = GAME_VAR(uint16_t, ADDR(Ask_RunStep));
    switch (state & 0xff) {
    case 0x80: {
        if (CALL(Effect_TargetIsThere, effect, 0, 0) == 0)
            return 0;
        uint32_t target = CALL(Effect_GetTarget, effect, 0);
        uint32_t target_player = target & 0xff;
        uint32_t target_place = target >> 8 & 0xff;

        if (CALL(Effect_GetsPastBigShieldGardna, effect, target_player, target_place) == 0 ||
            CALL(Place_ReturnToDeckBy, effect, target_player, target_place) == 0)
            return 0;
        Ask_CostStep &= 0xff00;
        GAME_VAR(uint16_t, ADDR(Ask_RunStep)) = PLAYER_OF(effect->player)->hand_count << 8 | Ask_RunStep;
        return 0x7f;
    }
    case 0x7f: {
        uint32_t player = effect->player;

        if (PLAYER_OF(player)->hand_count == 0)
            return 0x7e;
        if (PLAYER_OF(player)->hand[0].owner != player)
            Ask_CostStep = (Ask_CostStep & 0xff01) | 1;
        CALL(Hand_ToDeck, effect->player, 0, 1);
        return 0x7f;
    }
    case 0x7e:
        CALL(Event_Post, EVENT_OF(effect->player, 0x60), 1, 0, 0);
        if ((Ask_CostStep & 0xff) != 0)
            CALL(Event_Post, EVENT_OF(effect->player ^ 1, 0x60), 1, 0, 0);
        return 0x7d;
    case 0x7d:
        CALL(Player_Draw, effect->player, state >> 8);
        return 0x7c;
    }
    return 0;
}

GAME_FN(0x5909a0, CDECLCALL, uint16_t, Run_TornadoBird, (Effect *effect))
{
    if (effect->negated)
        return 0;
    if (effect->target_count != 2)
        return 0;
    uint32_t mask = 0;
    int32_t index = 0;
    do {
        uint32_t target = CALL(Effect_GetTarget, effect, index);
        uint32_t present = CALL(Effect_TargetIsThere, effect, index, 0);
        if (present != 0) {
            uint32_t player = target & 1;
            uint32_t place = (target >> 8) & 0xff;
            mask |= 1u << ((place + player * 16) & 0x1f);
        }
        index++;
    } while (index < effect->target_count);
    CALL(Field_ReturnToHandBy, effect, mask);
    return 0;
}

GAME_FN(0x5912b0, CDECLCALL, uint32_t, Run_Spiritualism, (Effect *effect)) {
    if (CALL(Effect_TargetIsThere, effect, 0, 0) == 0) {
        return 0;
    }

    uint32_t target = CALL(Effect_GetTarget, effect, 0);
    uint32_t target_player = target & 0xff;
    uint32_t target_place_no = (target >> 8) & 0xff;
    uint32_t result = CALL(Place_ReturnToHandBy, effect, target_player, target_place_no);
    return result & 0xffff0000u;
}

GAME_FN(0x591760, CDECLCALL, uint16_t, Run_BurialFromDifferentDimension, (Effect *effect, Effect *cause)) {
    if (effect->negated) {
        return 0;
    }

    switch (Ask_RunStep) {
    case 0x7d: {
        for (int i = 1; i <= 3; i++) {
            uint32_t entry = CALL(Selection_GetEntryByNumber, i);
            Card *card = (Card *)entry;
            uint32_t word = card->word;
            uint32_t player = effect->player;
            uint32_t source = (Card_Serial(word) << 8) | (PLACE_BANISHED << 1) | player;
            uint32_t destination = (entry & 0xffff0000u) | player | 0x11c;
            CALL(Event_Post, EVENT_MOVE_CARD, source, destination, 0);
        }
        return 0;
    }
    case 0x7e: {
        uint32_t kind = CALL(Card_Kind, effect->id) & 0xffffu;
        CALL(Selection_Open, effect->player, 9, kind, 0);
        return 0x7d;
    }
    case 0x80: {
        if (CALL(CanUse_BurialFromDifferentDimension, effect, cause, 0) == 0) {
            return 0;
        }
        uint16_t step_word = GAME_VAR(uint16_t, ADDR(Ask_RunStep));
        uint8_t step = Ask_RunStep;
        GAME_VAR(uint16_t, ADDR(Ask_RunStep)) = step_word ^ (uint16_t)(uint8_t)((step - 1) ^ step);
    }
    /* fall through */
    case 0x7f: {
        if (CALL(Selection_Build, effect->player, KIND_BURIAL_FROM_A_DIFFERENT_DIMENSION, 0) != 0) {
            CALL(Dialog_SetText, 0x5a);
            return 0x7e;
        }
        break;
    }
    }
    return 0;
}

GAME_FN(0x591890, CDECLCALL, uint32_t, Run_SpiritElimination, (Effect *effect)) {
    uint32_t result = (uint32_t)effect;
    if (!effect->negated) {
        result = CALL(Player_AddMark, effect->player, effect->id, 3);
    }
    return result & 0xffff0000u;
}
