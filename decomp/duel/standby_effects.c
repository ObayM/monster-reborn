/* What single cards do in the standby phase */
#include "../cards.h"

/* Blind Destruction: wherever it lies face up, roll a die and destroy every face-up monster whose level
 * matches (a level above 6 counts as 6) */
GAME_FN(0x5a5ce0, CDECLCALL, uint32_t, Standby_BlindDestruction, (uint32_t player))
{
    uint32_t any = CALL(Field_CountMonstersIf, 1, 1, 0);
    any += CALL(Field_CountMonstersIf, 0, 1, 0);
    if (!any) return 1;

    for (; ENDING < 5; ENDING_STEP(ENDING + 1)) {
        uint32_t place = ENDING + 5;
        uint32_t id = PLACE_OF(player, place)->card.id;
        if (!CALL(Place_HasActive, player, place, KIND_BLIND_DESTRUCTION)) continue;

        uint32_t thrown = CALL(Rand_Range, 6) + 1;
        uint32_t destroyed = 0;
        CALL(Event_ShowEffect, player, id, place);
        send_message(EVENT_OF(player, EVENT_ROLL_DICE), thrown, place, 0);
        for (uint32_t other = 0; other < 2; other++)
            for (uint32_t spot = 0; spot < 5; spot++) {
                Place *there = PLACE_OF(other, spot);
                if (!there->card.id || !there->face_up) continue;
                uint32_t level = CALL(Card_Level, there->card.id) & 0xffff;
                if ((level > 6 ? 6 : level) == thrown)
                    destroyed |= 1u << (other * 16 + spot);
            }
        CALL(Field_Destroy, player, id, destroyed);
    }
    return 1;
}

/* the links of a place, from Place.link_count on */
typedef struct PlaceLinks {
    uint16_t count;
    uint16_t from[32];
    Link links[32];
} PlaceLinks;

/* Interdimensional Matter Transporter: the monster it banished comes back */
GAME_FN(0x5a5ea0, CDECLCALL, uint32_t, Standby_InterdimensionalMatter, (uint32_t player)) {
    if (CALL(Player_HasMark, player, KIND_INTERDIMENSIONAL_MATTER_TRANSPORTER) == 0) return 1;

    PlaceLinks *marks = (PlaceLinks *)((uint8_t *)&Player_MarkCount + (player & 1) * 0xd44u);
    uint16_t count = marks->count;
    if (count == 0) return 1;

    for (uint32_t i = 0; i < count; i++) {
        uint16_t id = marks->from[i];
        if (marks->links[i].type != LINK_MARK) continue;
        if ((uint16_t)CALL(Card_Kind, id) != KIND_INTERDIMENSIONAL_MATTER_TRANSPORTER) continue;

        uint8_t serial = marks->links[i].value;
        uint32_t found = CALL(Card_FindLocation, serial);
        if ((found >> 8 & 0xff) != PLACE_BANISHED) continue;

        uint32_t holder = found & 0xff;
        uint8_t *how = (uint8_t *)&Player_BanishedHow + ((found >> 16) + (holder & 1) * 0x6a2u) * 2;
        if (how[0] != 0x40) continue;

        uint8_t taken = how[1];
        uint32_t owner = taken & 1;
        uint32_t place = taken >> 4;
        uint32_t card = CALL(Card_FromKind, KIND_INTERDIMENSIONAL_MATTER_TRANSPORTER);
        CALL(Event_ShowCard, player, card);
        CALL(Event_PutOnField, holder, PLACE_BANISHED, serial, owner, place, taken >> 1 & 1, taken >> 2 & 1);
        if (owner != holder) CALL(Event_Post, EVENT_OF(owner, EVENT_SET_PLACE_FLAG), place, PLACE_FLAG_STOLEN, 0);
        CALL(Event_Post, EVENT_OF(owner, EVENT_SET_PLACE_FLAG), place, 0x11, 0);
        return 0;
    }
    return 1;
}

/* Skull Archfiend of Lightning: during the standby phase its controller pays 300 life points for it */
GAME_FN(0x5a6030, CDECLCALL, uint32_t, Standby_SkullArchfiend, (uint32_t player))
{
    if (ENDING > 4)
        return 1;

    for (;;) {
        uint32_t place = ENDING;
        uint32_t kind = PLACE_OF(player, place)->card.id;
        uint32_t pays = CALL(Place_HasActive, player, place, KIND_SKULL_ARCHFIEND_OF_LIGHTNING) != 0;

        if (pays) {
            CALL(Event_ShowEffect, player, kind, place);
            CALL(Player_TakeDamage, player, 300);
        }

        /* on to the next place on the list */
        uint32_t state = Duel_ListState;
        uint32_t mask = (((state & 0xff00) + 0x100) ^ state) & 0x7f00;
        Duel_ListState = state ^ mask;

        if (pays)
            return 0;
        if (ENDING > 4)
            return 1;
    }
}

static void AdvanceListSlot(void)
{
    uint32_t state = Duel_ListState;
    uint32_t step = (((state & 0xff00) + 0x100) ^ state) & 0x7f00;
    *(uint16_t *)&Duel_ListState ^= (uint16_t)step;
}

GAME_FN(0x5a6120, CDECLCALL, uint32_t, Standby_AxeDragonute, (uint32_t player)) {
    while ((Duel_ListState & 0x7f00) <= 0x400) {
        uint32_t slot = (Duel_ListState >> 8) & 0x7f;
        Place *place = PLACE_OF(player, slot);
        uint32_t kind = place->card.id;

        if (CALL(Place_HasActive, player, slot, KIND_AXE_DRAGONUTE) != 0 && CALL(Field_CountMonsters, player) == 1) {
            CALL(Event_ShowEffect, player, kind, slot);
            if (!place->defense) {
                CALL(Monster_SwitchPositionBy, player, slot, 0, 0, 0);
            }
            CALL(Place_ChangeFlag, player, slot, PLACE_FLAG_POSITION_LOCKED, 1);
            AdvanceListSlot();
            return 0;
        }
        AdvanceListSlot();
    }
    return 1;
}

GAME_FN(0x5a6240, CDECLCALL, uint32_t, Standby_Granadora, (uint32_t player)) {
    if ((Duel_ListState & 0x7f00) > 0x400) {
        return 1;
    }

    for (;;) {
        uint32_t slot = (Duel_ListState >> 8) & 0x7f;
        Place *place = PLACE_OF(player, slot);
        uint32_t kind = place->card.id;

        if (CALL(Place_HasActive, player, slot, KIND_GRANADORA) != 0 && !place->defense) {
            CALL(Event_ShowEffect, player, kind, slot);
            CALL(Player_GainLife, player, 1000);
            AdvanceListSlot();
            return 0;
        }

        AdvanceListSlot();
        if ((Duel_ListState & 0x7f00) > 0x400) {
            return 1;
        }
    }
}

GAME_FN(0x5a6340, CDECLCALL, uint32_t, Standby_DancingFairy, (uint32_t player)) {
    if ((Duel_ListState & 0x7f00) > 0x400) {
        return 1;
    }

    for (;;) {
        uint32_t slot = (Duel_ListState >> 8) & 0x7f;
        Place *place = PLACE_OF(player, slot);
        uint32_t kind = place->card.id;

        if (CALL(Place_HasActive, player, slot, KIND_DANCING_FAIRY) != 0 && place->defense) {
            CALL(Event_ShowEffect, player, kind, slot);
            CALL(Player_GainLife, player, 1000);
            AdvanceListSlot();
            return 0;
        }

        AdvanceListSlot();
        if ((Duel_ListState & 0x7f00) > 0x400) {
            return 1;
        }
    }
}

GAME_FN(0x5a6440, CDECLCALL, uint32_t, Standby_WhiteMagicianPikeru, (uint32_t player)) {
    while ((Duel_ListState & 0x7f00) <= 0x400) {
        uint32_t slot = (Duel_ListState >> 8) & 0x7f;
        Place *place = PLACE_OF(player, slot);
        uint32_t kind = place->card.id;

        if (CALL(Place_HasActive, player, slot, KIND_WHITE_MAGICIAN_PIKERU) != 0) {
            CALL(Event_ShowEffect, player, kind, slot);
            CALL(Player_GainLife, player, 800);
            AdvanceListSlot();
            return 0;
        }

        AdvanceListSlot();
    }
    return 1;
}

/* Marie the Fallen One: gain 200 life points for every copy of it in the graveyard */
GAME_FN(0x5a6530, CDECLCALL, uint32_t, Standby_MarieTheFallenOne, (uint32_t player))
{
    if (!CALL(Grave_CountKind, player, KIND_MARIE_THE_FALLEN_ONE)) return 1;

    Player *self = PLAYER_OF(player);
    if (!self->grave_count) return 1;

    Card *grave = self->grave;
    for (uint32_t index = 0; index < self->grave_count; index++) {
        if ((uint16_t)CALL(Card_Kind, grave[index].id) != KIND_MARIE_THE_FALLEN_ONE) continue;
        uint32_t word = grave[index].word;
        if (CALL(Card_IsProhibited, word & 0xfff, Card_Serial(word))) continue;
        word = grave[index].word;
        uint32_t card = CALL(Card_FromKind, KIND_MARIE_THE_FALLEN_ONE);
        CALL(Event_ShowEffectAt, player, PLACE_GRAVE, card, Card_Serial(word));
        CALL(Player_GainLife, player, 200);
    }
    return 1;
}

/* the standby list moves on one place: the step counter in bits 8 to 14 of Duel_ListState counts up */
static void Standby_NextStep(void) {
    uint32_t state = Duel_ListState;
    uint32_t changed = (((state & 0xff00) + 0x100) ^ state) & 0x7f00;
    uint16_t word = GAME_VAR(uint16_t, ADDR(Duel_ListState));
    GAME_VAR(uint16_t, ADDR(Duel_ListState)) = (uint16_t)(word ^ changed);
}

/* Graverobber's Retribution: in the standby phase, each of the player's spells and traps deals the other
 * player 100 damage for every one of their own monsters that is banished */
GAME_FN(0x5A6630, CDECLCALL, uint32_t, Standby_GraverobbersRetribution, (uint32_t player)) {
    uint32_t state = Duel_ListState;
    if ((state & 0x7f00) == 0) {
        /* the card sits among the spells and traps, so the first run starts at step 5 = place 5 */
        GAME_VAR(uint16_t, ADDR(Duel_ListState)) = (uint16_t)((state & 0x85ff) | 0x0500);
        state = Duel_ListState;
    }
    if ((state & 0x7f00) >= 0x0a00) {
        return 1;
    }

    /* the player's table offset has to survive the calls, so it is kept in a slot of the original frame */
    uint32_t player_offset = (player & 1) * 0xd44;
    uint32_t *slot = (uint32_t *)((uint8_t *)guest_frame() + 4);
    *slot = player_offset;

    do {
        uint32_t place = (state >> 8) & 0x7f;
        uint32_t card = GAME_VAR(uint32_t, ADDR(Place_Card) + player_offset + place * 0x90) & 0xfff;

        if (CALL(Place_HasActive, player, place, KIND_GRAVEROBBERS_RETRIBUTION)) {
            uint32_t count = CALL(Banished_CountMonsters, 1 - player, 1);
            if (count != 0) {
                CALL(Event_ShowEffect, player, card, place);
                CALL(Player_TakeDamage, 1 - player, count * 100);
                Standby_NextStep();
                return 0;
            }
            player_offset = *slot;
        }

        Standby_NextStep();
        state = Duel_ListState;
    } while ((state & 0x7f00) < 0x0a00);

    return 1;
}

/* Burning Land: the player who owns the card loses 500 life points in each standby phase */
GAME_FN(0x5A6760, CDECLCALL, uint32_t, Standby_BurningLand, (uint32_t player)) {
    uint32_t state = Duel_ListState;
    if ((state & 0x7f00) >= 0x0a00) {
        return 1;
    }

    do {
        /* the spell and trap zones of the two players one after the other */
        uint32_t step = (state >> 8) & 0x7f;
        uint32_t place = step % 5 + 5;
        uint32_t owner = (step / 5) ^ player;
        uint32_t card = PLACE_OF(owner, place)->card.id;

        if (CALL(Place_HasActive, owner, place, 0x51f)) {
            CALL(Event_ShowEffect, owner, card, place);
            CALL(Player_TakeDamage, player, 500);
            Standby_NextStep();
            return 0;
        }

        Standby_NextStep();
        state = Duel_ListState;
    } while ((state & 0x7f00) < 0x0a00);

    return 1;
}

GAME_FN(0x5a6870, CDECLCALL, uint32_t, Standby_MaskOfDispel, (uint32_t param_1))
{
    uint32_t g = Duel_ListState;

    if ((g & 0x7f00) < 0x500) {
        uint32_t side = param_1 & 1;
        uint32_t edi = param_1;

        do {
            uint32_t esi = ((g >> 8) & 0x7f) + 5;
            uint32_t ebx = (&Place_Card)[esi * 0x24 + side * 0x351] & 0xfff;

            if (CALL(Place_HasActive, edi, esi, 0x589) != 0) {
                edi = CALL(Place_AttachedTo, edi, esi) & 0xffff;

                if (edi != 0xffff) {
                    CALL(Event_ShowEffect, param_1, ebx, esi);
                    CALL(Player_TakeDamage, edi & 0xff, 500);

                    g = Duel_ListState;
                    {
                        uint32_t toggle = (((g & 0xff00) + 0x100) ^ g) & 0x7f00;
                        Duel_ListState = g ^ toggle;
                    }
                    return 0;
                }

                edi = param_1;
            }

            g = Duel_ListState;
            {
                uint32_t toggle = (((g & 0xff00) + 0x100) ^ g) & 0x7f00;
                Duel_ListState = g ^ toggle;
            }
            g = Duel_ListState;
        } while ((g & 0x7f00) < 0x500);
    }

    return 1;
}

GAME_FN(0x5a6990, CDECLCALL, uint32_t, Standby_NightmareWheel, (uint32_t param_1)) {
    uint32_t g = Duel_ListState;
    if ((g & 0x7f00) >= 0x500)
        return 1;
    for (;;) {
        uint32_t slot = ((g >> 8) & 0x7f) + 5;
        uint32_t side = param_1 & 1;
        uint32_t val = *(uint32_t *)(ADDR(Place_Card) + slot * 0x90 + side * 0xD44) & 0xfff;
        if (CALL(Place_HasActive, param_1, slot, 0x58b) != 0) {
            uint32_t u = CALL(Place_AttachedTo, param_1, slot) & 0xffff;
            if (u != 0xffff) {
                CALL(Event_ShowEffect, param_1, val, slot);
                CALL(Player_TakeDamage, u & 0xff, 0x1f4);
                uint32_t gp = Duel_ListState;
                uint32_t m = (((gp & 0xff00) + 0x100) ^ gp) & 0x7f00;
                Duel_ListState = gp ^ m;
                return 0;
            }
        }
        uint32_t gp = Duel_ListState;
        uint32_t m = (((gp & 0xff00) + 0x100) ^ gp) & 0x7f00;
        Duel_ListState = gp ^ m;
        g = Duel_ListState;
        if ((g & 0x7f00) >= 0x500)
            return 1;
    }
}

/* Snatch Steal: in every standby phase its controller's opponent gains 1000 life */
GAME_FN(0x5A6AB0, CDECLCALL, uint32_t, Standby_SnatchSteal, (uint32_t player)) {
    uint32_t controller = 1 - player;

    if (DUEL.list_step >= 5) {
        return 1;
    }

    for (;;) {
        uint32_t place = DUEL.list_step + PLACE_SPELL;
        uint32_t kind = PLACE_OF(controller, place)->card.id;

        if (CALL(Place_HasActive, controller, place, KIND_SNATCH_STEAL)) {
            CALL(Event_ShowEffect, controller, kind, place);
            CALL(Player_GainLife, player, 1000);
            DUEL.list_step++;
            return 0;
        }

        DUEL.list_step++;
        if (DUEL.list_step >= 5) {
            return 1;
        }
    }
}

GAME_FN(0x5a6bb0, CDECLCALL, uint32_t, Standby_EyeOfTruth, (uint32_t param_1)) {
    uint32_t ebx, ebp, slot, edi, g, mask;
    g = Duel_ListState;
    if ((g & 0x7f00) >= 0x500)
        return 1;
    ebx = 1 - param_1;
    ebp = (ebx & 1) * 0xd44;
    for (;;) {
        g = Duel_ListState;
        slot = ((g >> 8) & 0x7f) + 5;
        edi = *(uint32_t *)((uint8_t *)ADDR(Place_Card) + slot * 0x90 + ebp) & 0xfff;
        if (CALL(Place_HasActive, ebx, slot, 0x445) != 0) {
            if (CALL(Hand_FindSpell, 1 - ebx) != 0xffffffffU) {
                CALL(Event_ShowEffect, ebx, edi, slot);
                CALL(Player_GainLife, 1 - ebx, 1000);
                g = Duel_ListState;
                mask = (((g & 0xff00) + 0x100) ^ g) & 0x7f00;
                GAME_VAR(uint16_t, ADDR(Duel_ListState)) ^= (uint16_t)mask;
                return 0;
            }
        }
        g = Duel_ListState;
        mask = (((g & 0xff00) + 0x100) ^ g) & 0x7f00;
        GAME_VAR(uint16_t, ADDR(Duel_ListState)) ^= (uint16_t)mask;
        if ((Duel_ListState & 0x7f00) >= 0x500)
            return 1;
    }
}

/* The standby effect of Minor Goblin Official: each of its copies face up on the field costs the other
 * player 500 life, one spell place at a time. */
/* on to the next step of the phase's list of effects (the list wraps at 0x7f) */
static void List_Next(void) {
    uint32_t state = Duel_ListState;
    uint16_t word = GAME_VAR(uint16_t, ADDR(Duel_ListState));
    GAME_VAR(uint16_t, ADDR(Duel_ListState)) = word ^ (uint16_t)((((state & 0xff00) + 0x100) ^ state) & 0x7f00);
}

GAME_FN(0x5a6cc0, CDECLCALL, uint32_t, Standby_MinorGoblinOfficial, (uint32_t player)) {
    uint32_t holder = 1 - player;

    if ((Duel_ListState & 0x7f00) >= 0x500) return 1;
    for (;;) {
        uint32_t state = Duel_ListState;
        uint32_t place = ((state >> 8) & 0x7f) + PLACE_SPELL;
        uint32_t card = PLACE_OF(holder, place)->card.id;

        if (CALL(Place_HasActive, holder, place, KIND_MINOR_GOBLIN_OFFICIAL)) {
            CALL(Event_ShowEffect, holder, card, place);
            CALL(Player_TakeDamage, player, 500);
            List_Next();
            return 0;
        }
        List_Next();
        if ((Duel_ListState & 0x7f00) >= 0x500) return 1;
    }
}
