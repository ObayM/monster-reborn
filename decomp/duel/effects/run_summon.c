/* Effects that summon monsters */
#include "../../cards.h"
#include "../../types/chain.h"
#include "../../types/cursor.h"
#include "../../types/summon.h"

/* Red-Eyes, Zoa and Level Up! bring their next form out of the deck */
GAME_FN(0x583f40, CDECLCALL, uint32_t, Run_SummonNextForm, (Effect *effect)) {
    uint32_t player = effect->player ^ effect->by_other;
    uint32_t kind = CALL(Card_Kind, effect->id) & 0xffff;
    uint32_t target;

    switch (kind) {
    case KIND_RED_EYES_B_DRAGON: target = KIND_RED_EYES_BLACK_METAL_DRAGON; break;
    case KIND_ZOA: target = KIND_METALZOA; break;
    case KIND_LEVEL_UP: target = KIND_SILENT_MAGICIAN_LV8; break;
    default: target = (uint32_t)effect;
    }

    if (effect->negated)
        return target & 0xffff0000;

    /* the steps of the ask script */
    switch (Ask_RunStep) {
    case 0x7e:
        return CALL(Event_Post, EVENT_OF(player, EVENT_SHUFFLE_DECK), 0, 0, 0) & 0xffff0000;
    case 0x7f:
        CALL(Deck_GetCard, player, CALL(Card_FromKind, target), ADDR(Run_Card));
        return (CALL(Summon_SpecialAsk, player, ADDR(Run_Card), 1, 1, 0xd, player) & 0xffff0000) | 0x7e;
    case 0x80:
        if (CALL(Deck_CountKind, player, target) == 0)
            return 0;
        if (CALL(Player_CanSpecialSummon, player) == 0)
            return 0;
        return CALL(Field_CountFreeZones, player) != 0 ? 0x7f : 0;
    }

    return target & 0xffff0000;
}

typedef struct {
    uint16_t card;  /* 0x00  the Elegant Egotist that was used */
    uint16_t from;  /* 0x02  low bit: the player */
    uint8_t  flags; /* 0x04 */
} ElegantEgotistStep;
_Static_assert(offsetof(ElegantEgotistStep, card) == 0 &&
               offsetof(ElegantEgotistStep, from) == 2 &&
               offsetof(ElegantEgotistStep, flags) == 4, "ElegantEgotistStep");

/* Elegant Egotist: special summon a Harpie from the hand or the deck */
GAME_FN(0x5846b0, CDECLCALL, uint16_t, Run_ElegantEgotist, (ElegantEgotistStep *step, uint32_t cause)) {
    if ((step->flags & 4) != 0)
        return 0;

    switch (Ask_RunStep) {
    case 0x7d:
        if (CALL(Selection_GetPickedType) == 2) {
            uint32_t player = step->from;
            CALL(Event_Post, ((player & 1) << 15) | 0x60, 0, 0, 0);
        }
        return 0;
    case 0x7e: {
        uint32_t picked;
        CALL(Table_GetEntry);
        picked = CALL(Selection_GetPickedType);
        if (picked == 1) {
            picked = CALL(Table_GetEntry);
            picked = CALL(Hand_FindCard, step->from & 1, picked);
            CALL(Summon_SpecialAsk, step->from & 1, CALL(Table_GetEntry), 1, 1, PLACE_HAND, picked);
        } else if (picked == 2) {
            picked = CALL(Table_GetEntry);
            CALL(Summon_SpecialAsk, step->from & 1, picked, 1, 1, PLACE_DECK, step->from & 1);
        }
        return 0x7d;
    }
    case 0x7f: {
        uint32_t kind = CALL(Card_Kind, step->card);
        CALL(Selection_Open, step->from & 1, 6, kind & 0xffff, 0);
        return 0x7e;
    }
    case 0x80:
        if (CALL(CanUse_ElegantEgotist, step, cause, 0) != 0) {
            if (CALL(Selection_Build, step->from & 1, KIND_ELEGANT_EGOTIST, 0) != 0) {
                uint32_t seats = GAME_VAR(uint32_t, ADDR(Duel_Seats));  /* bits 1 and 2: which players the computer plays */
                int32_t count, i;
                if (((((seats >> 1) & 3) >> (step->from & 1)) & 1) == 0) {
                    CALL(Dialog_SetText, 0x19);
                    return 0x7f;
                }
                count = (int32_t)CALL(Selection_Build, step->from & 1, KIND_ELEGANT_EGOTIST, 0);
                for (i = 0; i < count; i++) {
                    uint32_t kind = CALL(Card_Kind,
                        (uint32_t)(*(const uint16_t *)(ADDR(Selection_Cards) + i * 4) & 0xfff), 0) & 0xffff;
                    if (kind == KIND_HARPIE_LADY_SISTERS) {
                        CALL(Selection_Pick, (uint32_t)i);
                        return 0x7e;
                    }
                }
                for (i = 0; i < count; i++) {
                    uint32_t kind = CALL(Card_Kind,
                        (uint32_t)(*(const uint16_t *)(ADDR(Selection_Cards) + i * 4) & 0xfff), 0) & 0xffff;
                    if (kind == KIND_CYBER_HARPIE_LADY) {
                        CALL(Selection_Pick, (uint32_t)i);
                        return 0x7e;
                    }
                }
                for (i = 0; i < count; i++) {
                    uint32_t kind = CALL(Card_Kind,
                        (uint32_t)(*(const uint16_t *)(ADDR(Selection_Cards) + i * 4) & 0xfff), 0) & 0xffff;
                    if (kind == KIND_HARPIE_LADY) {
                        CALL(Selection_Pick, (uint32_t)i);
                        return 0x7e;
                    }
                }
                CALL(Cpu_PickCard, step->from & 1, step->card, 0);
                return 0x7e;
            } else {
                uint32_t seats = GAME_VAR(uint32_t, ADDR(Duel_Seats));
                if (((((seats >> 1) & 3) >> (step->from & 1)) & 1) == 0) {
                    CALL(Dialog_SetText, 0x15);
                    return 1;
                }
            }
        }
        return 0;
    default:
        return 0;
    }
}

/* Cyber Stein: special summons a monster from the fusion deck */
GAME_FN(0x585420, CDECLCALL, uint16_t, Run_CyberStein, (Effect *effect))
{
    if (effect->negated)
        return 0;

    uint32_t step = Ask_RunStep;
    uint32_t player = effect->player;

    switch (step) {
    case 0x7e: {
        uint32_t entry = CALL(Table_GetEntry, 1, 0, 0, PLACE_FUSION, player);
        CALL(Summon_Special, player, entry, 1, 0, 0, PLACE_FUSION, player);
        return 0;
    }
    case 0x7f: {
        uint32_t kind = CALL(Card_Kind, effect->id, 0);
        kind &= 0xffff;
        CALL(Selection_Open, player, 6, kind, 0);
        return 0x7e;
    }
    case 0x80:
        if (PLAYER_OF(player)->fusion_count == 0)
            return 0;
        if (CALL(Field_CountFreeZones, player) == 0)
            return 0;
        if (CALL(Player_CanSpecialSummon, player) == 0)
            return 0;
        if (IS_COMPUTER(player)) {
            CALL(Cpu_PickCard, player, effect->id, 0);
            return 0x7e;
        }
        CALL(Dialog_SetText, 0x1a);
        return 0x7f;
    }
    return 0;
}

/* Part 1 of the card's effect brings out the next form, everything else equips */
GAME_FN(0x586500, CDECLCALL, uint32_t, Run_LevelUp, (Effect *effect, uint32_t arg)) {
    if (effect->part == 1)
        return CALL(Run_SummonNextForm, effect, arg);
    return CALL(Run_Equip, effect, arg);
}

/* Ask_RunStep and Ask_RunCount as one word, here the count is how many of the three are done */
typedef struct RunState {
    uint16_t step : 8;
    uint16_t count : 8;
} RunState;

#define RUN (*(RunState *)ADDR(Ask_RunStep))

/* brings out Alpha, Beta and Gamma from the graveyard, one after the other */
GAME_FN(0x5877e0, CDECLCALL, uint16_t, Run_Valkyrion, (uint32_t p)) {
    Effect *effect = (Effect *)p;
    uint32_t user = effect->by_other ^ effect->player;

    if (effect->negated)
        return 0;

    uint8_t step = Ask_RunStep;
    if (step == 0x7e) {
        uint32_t released = CALL(Trigger_Release);
        return released & 0xffff0000u;
    }

    if (step != 0x7f) {
        if (step != 0x80)
            return 0;

        uint32_t found = CALL(Field_CountFreeZones, user);
        if ((int32_t)found < 3)
            return found & 0xffff0000u;
        found = CALL(Player_CanSpecialSummon, user);
        if (found == 0)
            return 0;
        found = CALL(Grave_CountKind, user, KIND_ALPHA_THE_MAGNET_WARRIOR);
        if (found == 0)
            return 0;
        found = CALL(Grave_CountKind, user, KIND_BETA_THE_MAGNET_WARRIOR);
        if (found == 0)
            return 0;
        found = CALL(Grave_CountKind, user, KIND_GAMMA_THE_MAGNET_WARRIOR);
        if (found == 0)
            return 0;
        RUN.count = 0;
        RUN.step--;
        CALL(Trigger_Hold);
    }

    uint32_t kind;
    switch (RUN.count) {
    case 0:
        kind = KIND_ALPHA_THE_MAGNET_WARRIOR;
        break;
    case 1:
        kind = KIND_BETA_THE_MAGNET_WARRIOR;
        break;
    case 2:
        kind = KIND_GAMMA_THE_MAGNET_WARRIOR;
        break;
    default:
        kind = p;
    }

    uint32_t card = CALL(Card_FromKind, kind);
    uint32_t found = CALL(Grave_GetCard, user, card, &p);     /* the argument's slot gets the card */
    if (found != 0)
        CALL(Summon_SpecialAsk, user, &p, 1, 0x20, 0xe, user);

    /* count one up, as a write of the whole word */
    uint16_t word = GAME_VAR(uint16_t, ADDR(Ask_RunStep));
    uint32_t next = ((word & 0xff00u) + 0x100u) ^ (word & 0xffu);
    GAME_VAR(uint16_t, ADDR(Ask_RunStep)) = next;
    return (next & 0xff00u) < 0x300u ? 0x7f : 0x7e;
}

/* Flute of Summoning Dragon: pick up to two dragons in the hand and special summon them */
GAME_FN(0x587f90, CDECLCALL, uint16_t, Run_FluteOfSummoningDragon, (Effect *effect)) {
    uint8_t buf[256];
    uint32_t state = Ask_RunStep;

    if (effect->negated) return 0;

    switch (state) {
    case 100:  /* done: let the trigger go */
        CALL(Trigger_Release);
        return 0;

    case 0x7d: {  /* a dragon was summoned: count it, and stop after two */
        uint32_t asked = GAME_VAR(uint16_t, ADDR(Ask_RunStep));
        uint32_t next = ((asked & 0xff00) + 0x100) ^ (asked & 0xff);
        GAME_VAR(uint16_t, ADDR(Ask_RunStep)) = (uint16_t)next;
        return ((next & 0xff00) < 0x200 ? 0x1b : 0) + 100;
    }

    case 0x7e:  /* wait for a card in the hand to be picked */
        if (Dialog_Answer != 0) {
            uint32_t spot;
            uint16_t card;

            if (CANCELLED) return 0x7f;
            if (!CALL(Pick_ClickedOn, 1)) return 0x7e;

            spot = ADDR(Player_Hand) + 4 * (Cursor_Index + (uint32_t)(FIELD(uint8_t, effect, 2) & 1) * 0x351);
            card = *(uint16_t *)(uintptr_t)spot;

            if ((int16_t)CALL(Card_Type, (uint32_t)(card & 0xfff)) != 1) return 0x7e;  /* dragons only */
            if (CALL(Card_IsSpecialSummonOnly, (uint32_t)(card & 0xfff))) return 0x7e;
            if (!CALL(Pick_IsConfirmed)) return 0x7e;

            {
                uint32_t player = FIELD(uint8_t, effect, 2) & 1;
                spot = ADDR(Player_Hand) + 4 * (Cursor_Index + player * 0x351);
                CALL(Summon_SpecialAsk, player, (uint32_t *)(uintptr_t)spot, 1, 0, 0xb, Cursor_Index);
            }
            return 0x7d;
        }
        break;

    case 0x80: {  /* the hand was shown: forget the count and drop back to the asking step */
        uint8_t step, delta;

        GAME_VAR(uint16_t, ADDR(Ask_RunStep)) &= 0x00ff;
        step = Ask_RunStep;
        delta = (uint8_t)((step - 1) ^ step);
        GAME_VAR(uint16_t, ADDR(Ask_RunStep)) ^= (uint16_t)delta;

        CALL(Trigger_Hold);
    }
    /* fall through */

    case 0x7f: {  /* ask which card to summon, then wait for the answer */
        int32_t usable = (int32_t)CALL(CanUse_FluteOfSummoningDragon, effect, 0, 0);
        if (usable != 0) {
            if (Ask_RunCount != 0) {
                CALL(Dialog_SetText, 0x23);
                CALL(Dialog_SetKind, 1, 0);
                return 0x7e;
            }
            CALL(Format_ExpandString, buf, 0x24, 0x1f5);
            CALL(Dialog_SetText, buf);
            Dialog_Answer = 1;
            return 0x7e;
        }
        break;
    }

    default:
        return 0;
    }

    return 100;
}

/* Monster Reborn: special summons a monster from a graveyard */
GAME_FN(0x5886c0, CDECLCALL, uint16_t, Run_MonsterReborn, (Effect *effect, uint32_t arg2)) {
    if (effect->negated)
        return 0;

    uint32_t step = (uint32_t)Ask_RunStep;
    if (step == 0x7f) {
        uint32_t player = effect->player;
        uint32_t spot = (uint32_t)Ask_RunCount << 8 | player;
        return CALL(Event_AddLink, player, effect->id, spot, LINK_CONTROL_MARK) & 0xffff0000;
    }
    if (step != 0x80)
        return (step - 0x80) & 0xffff0000;

    uint32_t usable = CALL(Effect_CanActivate, effect, arg2, 0);
    if (usable == 0)
        return 0;
    if (effect->target_count != 2)
        return usable & 0xffff0000;

    /* the monster to bring back; bit 12 of its card word says whose graveyard it lies in */
    Card picked;
    picked.word = (uint32_t)effect->targets[1] << 16 | effect->targets[0];
    uint32_t owner = picked.owner;

    uint32_t *slot = (uint32_t *)((uint8_t *)guest_frame() + 0x08u); /* arg2's slot, reused to hold the card word */
    *slot = picked.word;

    uint32_t zone = CALL(Field_FindFreeZone, effect->player);
    picked.word = *slot;
    GAME_VAR(uint16_t, ADDR(Ask_RunStep)) = (uint16_t)((zone & 0xff) << 8 | (uint32_t)Ask_RunStep);

    if (CALL(Grave_FindCard, picked.owner, slot) != 0) {
        uint32_t asked = CALL(Summon_SpecialAsk, effect->player, slot, 1, 0x20, 0x0e, owner);
        return (asked & 0xffff0000) | 0x7f;
    }
    return 0x7f;
}

#define MENU_STATE_BYTE GAME_VAR(uint8_t, ADDR(Menu_State))

/* Ultimate Offering: while its card still lies where it was played, let the player mark a monster
 * in their hand and, once one is marked, ask for the tributes it needs */
GAME_FN(0x588b70, CDECLCALL, uint16_t, Run_UltimateOffering, (Effect *effect, uint32_t unused)) {
    if (effect->negated)
        return 0;

    uint16_t from = effect->from;
    uint32_t offset = ((from >> 1) & 0x1f) * sizeof(Place) + (from & 1) * sizeof(Player);
    if ((uint16_t)(GAME_VAR(uint32_t, ADDR(Place_Card) + offset) & 0xfff) != effect->id)
        return 0;

    if (Duel_Flags & 1)     /* a fight is being worked out */
        return 0;

    if (effect->targets[0] == 0)
        return 0;

    switch (Ask_RunStep) {
    case 0x7e:      /* waiting for the player to choose a card */
        break;

    case 0x80:      /* ask whether the card may be summoned, and show the question */
        if (CALL(CanUse_UltimateOffering, effect, unused, 0) != 2)
            return 0;
        CALL(Dialog_SetText, 0x27);
        Menu_State &= 0xfffc;
        Menu_Cursor &= 0xff00;
        return 0x7e;

    default:
        return 0;
    }

    /* bit 1 of Menu_State: a card is picked */
    if ((MENU_STATE_BYTE & 2) == 0) {
        if (CALL(Cursor_IsOnCard) == 0) {
            uint32_t pressed = Input_Pressed;
            Menu_State &= 0xfffe;
            if (pressed & 0x102) {
                CALL(Pointer_HideAction);
                return 0x80;
            }
        } else {
            if (CALL(Cursor_HasMoved) != 0 || (MENU_STATE_BYTE & 1) == 0) {
                CALL(Pointer_HideAction);
                Menu_Cursor &= 0xff00;
                if (Cursor_Player == effect->player && Cursor_Place == PLACE_HAND) {
                    uint32_t card = CALL(Cursor_GetCard);
                    uint32_t actions = CALL(Summon_CheckNormal, FIELD(uint8_t, effect, 2) & 1, card);
                    Menu_Actions = actions;
                    /* the menu is open if there is something to do */
                    uint32_t toggle = ((uint16_t)actions != 0 ? 1u : 0u) ^ (Menu_State & 0xff);
                    toggle &= 1;
                    Menu_State ^= toggle;
                }
            }
            CALL(Cursor_Remember);
        }

        if (MENU_STATE_BYTE & 1) {
            CALL(Menu_Step);
        } else {
            Menu_Cursor &= 0xff00;
            CALL(Pointer_HideAction);
        }
        if ((MENU_STATE_BYTE & 2) == 0)
            return 0x7e;
    }

    uint32_t marks = MENU_STATE_BYTE & 0x78;
    if (CALL(Menu_StepSummon, marks == 0, 0, 0) != 0)
        return 0;
    if ((MENU_STATE_BYTE & 2) == 0)
        Menu_State &= 0xfffe;
    return 0x7e;
}

/* the id of the card whose effect this is */
static uint32_t Effect_CardId(uint8_t *effect) {
    return *(volatile uint16_t *)(effect + 0);
}

/* who the effect belongs to, 0 or 1 */
static uint32_t Effect_Player(uint8_t *effect) {
    return (uint32_t)(*(volatile uint8_t *)(effect + 2) & 1u);
}

/* true unless the computer plays the effect's owner */
static int Human_Plays(uint8_t *effect) {
    uint8_t seats = GAME_VAR(volatile uint8_t, ADDR(Duel_Seats));
    uint32_t seat_bit;

    seats >>= 1;
    seat_bit = (uint32_t)seats & 3u;
    if (Effect_Player(effect) != 0)
        seat_bit >>= 1;
    return (((uint8_t)(~seat_bit)) & 1u) != 0;
}

/* Last Will: after one of your monsters is destroyed, special summon a monster from your deck */
GAME_FN(0x589610, CDECLCALL, uint16_t, Run_LastWill, (uint8_t *effect)) {
    uint16_t from = *(volatile uint16_t *)(effect + 2);
    uint32_t result;
    uint32_t kind;

    if ((from & 0x3000) != 0x2000) {
        CALL(Player_AddMark, (uint32_t)(from & 1), Effect_CardId(effect), 3);
        if (Human_Plays(effect))
            CALL(Dialog_SetText, 0xa2);
        return 0;
    }

    switch (Ask_RunStep) {
    case 0x7c:
        result = ((uint32_t)from << 15) | 0x60;
        CALL(Event_Post, result, 0, 0, 0);
        return 0;

    case 0x7e:
        result = CALL(Table_GetEntry);
        CALL(Summon_SpecialAsk, Effect_Player(effect), result, 1, 0, 0xd, (uint32_t)(from & 1));
        return 0x7d;

    case 0x7f:
        result = CALL(Card_Kind, Effect_CardId(effect)) & 0xffff;
        CALL(Selection_Open, Effect_Player(effect), 6, result, 0);
        return 0x7e;

    case 0x80:
        result = CALL(Player_CanSpecialSummon, (uint32_t)(from & 1));
        if (result != 0) {
            result = CALL(Field_CountFreeZones, Effect_Player(effect));
            if (result != 0) {
                kind = CALL(Card_Kind, Effect_CardId(effect));
                result = CALL(Selection_Build, Effect_Player(effect), kind, 0);
                if (result != 0) {
                    kind = CALL(Card_Kind, (result & 0xffff0000u) | Effect_CardId(effect)) & 0xffff;
                    CALL(Player_DropMark, Effect_Player(effect), kind, 0);
                    if (Human_Plays(effect))
                        CALL(Dialog_SetText, 0x30);
                    return 0x7f;
                }
            }
        }
        return 0;

    default:
        return 0;
    }
}

/* Call Of The Haunted and Premature Burial */
GAME_FN(0x58a4a0, CDECLCALL, uint16_t, Run_ReviveWithLink, (Effect *effect)) {
    uint32_t from = effect->from;
    uint32_t player = from & 1;
    uint32_t place = (from >> 1) & 0x1f;
    /* the card lying in that place, PLACE_OF(player, place)->card.word */
    uint32_t table_card = *(const uint32_t *)(ADDR(Place_Card) + place * 0x90 + player * 0xd44);

    if ((table_card & 0xfff) != effect->id)
        return 0;

    switch (CHAIN_STATE.run_step) {
    case 0x64:
        CALL(Trigger_Release);
        return 0;
    case 0x7f: {
        uint16_t kind = (uint16_t)CALL(Card_Kind, effect->id);
        if (kind == KIND_CALL_OF_THE_HAUNTED) {
            uint32_t from = effect->from;
            uint32_t player = from & 1;
            uint32_t summon_spot = TABLE_SPOT(player, SUMMON.place);
            uint32_t card_spot = TABLE_SPOT(player, (from >> 1) & 0x1f);
            CALL(Event_AddLink, player, card_spot, summon_spot, LINK_WHILE_OUT);
        } else if (kind == KIND_PREMATURE_BURIAL) {
            uint32_t from = effect->from;
            uint32_t player = from & 1;
            uint32_t summon_spot = TABLE_SPOT(player, SUMMON.place);
            uint32_t card_spot = TABLE_SPOT(player, (from >> 1) & 0x1f);
            CALL(Place_LinkEquip, player, card_spot, summon_spot);
        }
        return 100;
    }
    case 0x80: {
        uint32_t card = ((uint32_t)effect->targets[1] << 16) | effect->targets[0];
        uint16_t effect_flags = effect->flags;
        uint32_t *slot = (uint32_t *)((uint8_t *)guest_frame() + 0xc);
        *slot = card;
        /* not negated, and the one target card is named */
        if ((effect_flags & 4) == 0 && (effect_flags & 0xe000) == 0x4000) {
            if (CALL(Grave_FindCard, player, (uint32_t)slot) != 0) {
                if (CALL(Field_CountFreeZones, effect->from & 1) != 0) {
                    if (CALL(Player_CanSpecialSummon, effect->from & 1) != 0) {
                        CALL(Trigger_Hold);
                        player = effect->from & 1;
                        CALL(Summon_Special, player, (uint32_t)slot, 1, 0, HOW_FROM_GRAVE, 0xe, player);
                        return 0x7f;
                    }
                }
            }
        }
        if ((uint16_t)CALL(Card_SpellIcon, effect->id) == 3)
            FIELD(uint8_t, effect, 4) |= 8;     /* to_grave: it goes to the graveyard after all */
        return 0;
    }
    }
    return 0;
}

#define SIDE_BIT(side) ((side) ? 0x8000 : 0)
#define WAIT Ask_CostStep
#define ASKING GAME_VAR(uint16_t, ADDR(Ask_RunStep))    /* the step, and the player in the upper half */

/* Cyber Jar: destroy all monsters, then each player draws five cards and may summon them. */
GAME_FN(0x58a880, CDECLCALL, uint16_t, Run_CyberJar, (uint8_t *effect))
{
    if (effect[4] & 4) return 0;
    uint32_t side = ASKING >> 8, id, owner;
    switch (ASKING & 0xff) {
    case 0x80:
        CALL(Field_DestroyBy, effect, 0x1f001f);
        if ((EFFECT_AT(effect) & 0xfc0) == 0x500) {
            CALL(Fighter_DestroyBy, effect, 0);
            CALL(Fighter_DestroyBy, effect, 1);
        }
        return 0x7f;
    case 0x7f:
        side = TURN_OF;
        uint16_t wait = (WAIT & 0xff00) | 5;
        ASKING = side << 8 | (ASKING & 0xff);
        WAIT = wait;
        FIELD(uint16_t, effect, 8) = 0;
        FIELD(uint16_t, effect, 6) = 0;
        FIELD(uint16_t, effect, 10) = CALL(Player_CanSpecialSummon, 0);
        FIELD(uint16_t, effect, 12) = CALL(Player_CanSpecialSummon, 1, 0);
        CALL(Event_Post, SIDE_BIT(ASKING & 0xff00) | 0xf1, 0x1e, 0, 0, 1, 0);
        CALL(Trigger_Hold);
        return 0x7e;
    case 0x7e: {
        if (!(COUNT(side, 4) & 0xff00)) return 0x7a;
        uint32_t *card = (uint32_t *)(ADDR(Player_Deck) + (side & 1) * SIDE);
        id = *card & 0xfff, owner = *card >> 12 & 1;
        CALL(Event_ShowFlip, side, id);
        if (!CALL(Hand_IsParasite, side, card, side, id)) {
            uint32_t kind = CALL(Card_Kind, id, 0xd, 0);
            CALL(Event_Post, SIDE_BIT(side) | 0x20, kind, 0xd, 0);
        }
        CALL(Event_Post, SIDE_BIT(side) | 0xf1, 0x1e, 0, 0);
        if (!CALL(Card_IsMonster, id, SIDE_BIT(side) | 0xf1, 0x1e, 0, 0) || (uint16_t)CALL(Card_Level, id) >= 5
            || CALL(Card_IsSpecialSummonOnly, id))
            return 0x7c;
        if ((int)CALL(Field_CountFreeZones, owner) > 0 && FIELD(uint16_t, effect, 10 + owner * 2)) {
            CALL(Card_Copy, ADDR(Run_Card), card);
            return 0x7d;
        }
        CALL(Deck_DiscardTop, side, 1, 0);
        return 0x7a;
    }
    case 0x7d:
        owner = GAME_VAR(uint32_t, ADDR(Run_Card)) >> 12 & 1;
        CALL(Summon_SpecialAsk, owner, ADDR(Run_Card), 0, 0, 0xd, side);
        FIELD(uint16_t, effect, 6 + owner * 2) |=
            1 << (CALL(Field_FindFreeZone, owner, owner, ADDR(Run_Card), 0, 0, 0xd, side) & 31);
        return 0x7a;
    case 0x7c:
        CALL(Event_Post, SIDE_BIT(side) | 0x61, 1, 1, 0);
        return 0x7a;
    case 0x7a:
        WAIT = (WAIT & 0xff00) | ((WAIT - 1) & 0xff);
        if (WAIT & 0xff) return 0x7e;
        WAIT = (WAIT & 0xff00) | 5;
        ASKING = ((1 - side) & 0xff) << 8 | (ASKING & 0xff);
        return (uint8_t)(ASKING >> 8) != TURN_OF ? 0x7e : 0x78;
    case 0x78:
        for (int i = 0; i < 2; i++) {
            side = TURN_OF ^ i;
            CALL(Field_ShuffleSetMonsters, side, FIELD(uint16_t, effect, 6 + side * 2));
        }
        for (int i = 0; i < 2; i++)
            CALL(Hand_PostShuffle, TURN_OF ^ i);
        CALL(Trigger_Release);
    }
    return 0;
}

/* whether the computer plays this player */
#define COMPUTER_PLAYS(player) ((((GAME_VAR(uint32_t, ADDR(Duel_Seats)) >> 1) & 3) >> ((player) & 31)) & 1)

/* One step of special summoning a card from the deck, the steps count down from 0x80 */
GAME_FN(0x58ac10, CDECLCALL, uint16_t, Run_SummonFromDeck, (uint8_t *plan)) {
    Effect *effect = (Effect *)plan;

    CALL(Table_GetEntry);

    if (FIELD(uint8_t, effect, 4) & 4)      /* negated */
        return 0;

    uint32_t step = (uint32_t)Ask_RunStep - 0x7b;      /* case 0 is step 0x7b */
    if (step > 5)
        return 0;

    switch (step) {
    case 0: {   /* shuffle the deck */
        uint16_t from = effect->from;
        CALL(Event_Post, (((uint32_t)from << 15) & 0xffff) | EVENT_SHUFFLE_DECK, 0, 0, 0);
        return 100;
    }

    case 1: {   /* summon the card onto the free place */
        uint32_t zone_player = FIELD(uint8_t, effect, 2) & 1;
        uint32_t card = CALL(Table_GetEntry);
        uint32_t player = FIELD(uint8_t, effect, 2) & 1;
        CALL(Summon_Special, player, card, 1, 0, 0, PLACE_DECK, zone_player);
        return 0x7b;
    }

    case 2:
        return 0x7c;

    case 3: {   /* offer the deck to pick a card from */
        uint32_t kind = CALL(Card_Kind, effect->id);
        uint32_t player = FIELD(uint8_t, effect, 2) & 1;
        CALL(Selection_Open, player, 6, kind & 0xffff, 0);
        return 0x7d;
    }

    case 4:     /* asked whether to summon at all */
        return Dialog_Answer != 0 ? 0x7e : 0;

    case 5: {   /* check that it can be done and who chooses */
        uint32_t player = FIELD(uint8_t, effect, 2) & 1;
        if (CALL(Field_CountFreeZones, player) == 0)
            return 0;
        player = FIELD(uint8_t, effect, 2) & 1;
        if (CALL(Player_CanSpecialSummon, player) == 0)
            return 0;
        uint32_t kind = CALL(Card_Kind, effect->id);
        player = FIELD(uint8_t, effect, 2) & 1;
        uint32_t picked = CALL(Selection_Build, player, kind, 0);

        if (picked != 0) {
            uint16_t from = effect->from;
            uint32_t who = (picked & 0xffff0000) | (from & 1);
            if (!COMPUTER_PLAYS(who)) {
                CALL(Dialog_SetText, 0x2f);
                CALL(Dialog_SetKind, DIALOG_YES_NO, 0);
                return 0x7f;
            }

            player = FIELD(uint16_t, effect, 2) & 1;
            uint32_t pick = CALL(Cpu_PickCard, player, effect->id, 0);
            return (int32_t)pick < 0 ? 0 : 0x7d;
        }

        player = FIELD(uint8_t, effect, 2) & 1;
        if (!COMPUTER_PLAYS(player))
            CALL(Dialog_SetText, 0x15);
        return 1;
    }

    default:
        return 0;
    }
}

/* Giant Germ, Nimble Momonga and Gravekeeper's Spy: a small bonus first, then more of the same card from the deck */
GAME_FN(0x58b040, CDECLCALL, uint16_t, Run_SummonCopies, (Effect *effect)) {
    uint8_t message[256];

    if (FIELD(uint8_t, effect, 4) & 4)      /* negated */
        return 0;

    uint8_t step = Ask_RunStep;
    switch (step) {
    case 0x1a:
    case 0x7e:      /* yes: take the copy out of the deck */
        if (Dialog_Answer != 0) {
            CALL(Deck_GetCard, FIELD(uint16_t, effect, 2) & 1, effect->id, ADDR(Run_Card));
            return 0x7d;
        }
        goto finish;

    case 0x1b:
        goto next_copy;

    case 100:
        CALL(Event_Post, (uint16_t)(FIELD(uint16_t, effect, 2) << 15) | EVENT_SHUFFLE_DECK, 1, 0, 0);
        /* fall through */
    case 99:
        CALL(Trigger_Release);
        return 0;

    case 0x7d: {    /* summon it, each card in its own position */
        uint32_t found = CALL(Card_Kind, effect->id);
        int16_t kind = (int16_t)found;
        if (kind == KIND_GIANT_GERM) {
            uint32_t player = FIELD(uint16_t, effect, 2) & 1;
            CALL(Summon_Special, player, ADDR(Run_Card), 1, 0, 0, PLACE_DECK, player);
            return 0x1b;
        }
        if (kind == KIND_NIMBLE_MOMONGA) {
            uint32_t player = FIELD(uint16_t, effect, 2) & 1;
            CALL(Summon_Special, player, ADDR(Run_Card), 0, 1, 0, PLACE_DECK, player);
            return 0x1b;
        }
        if (kind == KIND_GRAVEKEEPERS_SPY) {
            uint32_t player = FIELD(uint16_t, effect, 2) & 1;
            CALL(Summon_Special, player, ADDR(Run_Card), 0, 1, 0, PLACE_DECK, player);
            return 100;
        }
        return 0x1b;
    }

    case 0x80: {    /* the bonus */
        uint32_t found = CALL(Card_Kind, effect->id);
        int16_t kind = (int16_t)found;
        if (kind == KIND_GIANT_GERM) {
            uint32_t player = FIELD(uint16_t, effect, 2) & 1;
            CALL(Player_TakeDamage, 1 - player, 500);
        } else if (kind == KIND_NIMBLE_MOMONGA) {
            uint32_t player = FIELD(uint16_t, effect, 2) & 1;
            CALL(Player_GainLife, player, 1000);
        }
        return 0x7f;
    }

    case 0x7f:
        break;

    default:
        return 0;
    }

    if (CALL(Field_CountFreeZones, FIELD(uint16_t, effect, 2) & 1) == 0)
        return 0;
    if (CALL(Player_CanSpecialSummon, FIELD(uint16_t, effect, 2) & 1) == 0)
        return 0;
    {
        int player = FIELD(uint16_t, effect, 2) & 1;
        if (!COMPUTER_PLAYS(player)) {
            uint32_t kind = CALL(Card_Kind, effect->id);
            if (CALL(Selection_Build, FIELD(uint16_t, effect, 2) & 1, kind, 0) == 0) {
                CALL(Dialog_SetText, 0x15);
                return 1;
            }
        }
    }
    CALL(Trigger_Hold);

next_copy:
    if (CALL(Field_CountFreeZones, FIELD(uint16_t, effect, 2) & 1) == 0)
        goto finish;
    {
        uint32_t found = CALL(Card_Kind, effect->id);
        if (CALL(Selection_Build, FIELD(uint16_t, effect, 2) & 1, found, 0) == 0)
            goto finish;
        int player = FIELD(uint16_t, effect, 2) & 1;
        if (COMPUTER_PLAYS(player)) {
            Dialog_Answer = 1;
            return 0x7e;
        }

        /* ask with the card's name */
        {
            int16_t kind = (int16_t)CALL(Card_Kind, effect->id);
            uint32_t name;
            uint32_t text;
            if (kind == KIND_GIANT_GERM) {
                name = CALL(Card_Name, effect->id);
                text = 0x35;
            } else if (kind == KIND_NIMBLE_MOMONGA || kind == KIND_GRAVEKEEPERS_SPY) {
                name = CALL(Card_Name, effect->id);
                text = 0x34;
            } else {
                goto ask;
            }
            CALL(Format_ExpandString, message, text, name);
        }
    }

ask:
    CALL(Dialog_SetText, message);
    CALL(Dialog_SetKind, 1, 0);
    return (uint32_t)Ask_RunStep - 1;

finish:
    return (uint32_t)((Ask_RunStep < 100) + 99);
}

/* only the second part of the effect revives the card for both players */
GAME_FN(0x58b3d0, CDECLCALL, uint16_t, Run_SpearCretin, (Effect *effect, uint32_t flag))
{
    if (effect->part != 2) return 0;
    return CALL(Run_ReviveForBoth, effect, flag);
}

static uint16_t load16(const uint8_t *p) {
    return (uint16_t)((uint16_t)p[0] | ((uint16_t)p[1] << 8));
}

static uint32_t load32(const uint8_t *p) {
    return (uint32_t)p[0] | ((uint32_t)p[1] << 8) |
           ((uint32_t)p[2] << 16) | ((uint32_t)p[3] << 24);
}

static void store32(uint8_t *p, uint32_t v) {
    p[0] = (uint8_t)v;
    p[1] = (uint8_t)(v >> 8);
    p[2] = (uint8_t)(v >> 16);
    p[3] = (uint8_t)(v >> 24);
}

/* script of the cards that revive a monster for both players */
GAME_FN(0x58b400, CDECLCALL, uint16_t, Run_ReviveForBoth, (Effect *effect)) {
    uint8_t *base = (uint8_t *)effect;
    uint16_t state = GAME_VAR(uint16_t, ADDR(Ask_RunStep));
    uint32_t player = ((uint32_t)state >> 8) ^ DUEL.phase.player;
    uint32_t cmd = (uint32_t)state & 0xffu;

    if (effect->negated)
        return 0;

    switch (cmd) {
    case 0x64:
        CALL(Trigger_Release);
        return 0;
    case 0x7e: {
        uint16_t next = (uint16_t)((((uint32_t)state & 0xff00u) + 0x100u) ^ ((uint32_t)state & 0xffu));
        GAME_VAR(uint16_t, ADDR(Ask_RunStep)) = next;
        return ((next & 0xff00u) < 0x200u) ? 0x7f : 0x64;
    }
    case 0x7f: {
        uint8_t *card = (uint8_t *)guest_frame() + 0xc;
        uint32_t found = CALL(Field_CountFreeZones, player);
        if (found != 0 &&
            ((GAME_VAR(uint8_t, ADDR(Ask_CostStep)) >> (player & 0x1f)) & 1u) != 0 &&
            load16(base + player * 4u + 6u) != 0) {
            uint32_t off = player * 4u + 6u;
            store32(card, load32(base + off));
            found = CALL(Grave_FindCard, player, card);
            if (found != 0) {
                uint16_t kind = (uint16_t)CALL(Card_Kind, load16(base));
                if (kind == KIND_SPEAR_CRETIN) {
                    uint32_t only = CALL(Card_IsSpecialSummonOnly, load32(card) & 0xfff);
                    CALL(Summon_SpecialAsk, player, card, (only != 0) ? 1u : 0u, 0x20u, 0xeu, player);
                } else if (kind == KIND_THE_SHALLOW_GRAVE) {
                    CALL(Summon_Special, player, card, 0u, 1u, 0x20u, 0xeu, player);
                    return 0x7e;
                }
            }
        }
        return 0x7e;
    }
    case 0x80: {
        GAME_VAR(uint16_t, ADDR(Ask_RunStep)) = (uint16_t)(state & 0xffu);

        uint8_t can0 = (uint8_t)CALL(Player_CanSpecialSummon, 0u);
        uint16_t can1 = (uint16_t)CALL(Player_CanSpecialSummon, 1u);

        uint8_t old_byte = GAME_VAR(uint8_t, ADDR(Ask_CostStep));
        uint16_t old_low = Ask_CostStep;
        uint16_t old_high = GAME_VAR(uint16_t, ADDR(Ask_TargetStep));

        uint16_t low = (uint16_t)(
            ((uint16_t)((uint32_t)can0 ^ (uint32_t)old_byte) ^ old_low) |
            (uint16_t)((can1 & 0x7fu) << 1)
        );
        GAME_VAR(uint32_t, ADDR(Ask_CostStep)) = ((uint32_t)old_high << 16) | (uint32_t)low;

        CALL(Trigger_Hold);
        return 0x7f;
    }
    default:
        return 0;
    }
}

/* Special summons the card the effect names out of the graveyard */
GAME_FN(0x58ceb0, CDECLCALL, uint16_t, Run_TimeMachine, (Effect *effect)) {
    if (effect->negated || !CALL(Field_CountFreeZones, effect->player) ||
        !CALL(Player_CanSpecialSummon, effect->player))
        return 0;

    uint32_t value = effect->value;
    uint32_t spot = CALL(Card_FindLocation, value & 0xff);
    if ((spot >> 8 & 0xff) != PLACE_GRAVE)
        return 0;

    Place *card = (Place *)(uintptr_t)CALL(Card_At, spot & 0xff, PLACE_GRAVE, spot >> 16);
    CALL(Summon_Special, value >> 8 & 1, card, 1, value >> 13 & 1, 0x20, PLACE_GRAVE, spot & 0xff);
    return 0;
}

/* Dark Magic Curtain's special summon, stepped by Ask_RunStep. */
GAME_FN(0x58dec0, CDECLCALL, uint16_t, Run_DarkMagicCurtain, (Effect *effect)) {
    if (!effect->negated) {
        switch (Ask_RunStep) {
        case 0x7e: {
            CALL(Event_Post, EVENT_OF(effect->player, EVENT_SHUFFLE_DECK), 0, 0, 0);
            return 0x7d;
        }
        case 0x7f: {
            uint32_t side = effect->player;
            CALL(Summon_SpecialAsk, side, ADDR(Selection_Cards), 1, 0, 0x0d, side);
            return 0x7e;
        }
        case 0x80: {
            uint32_t side = effect->player;
            if (CALL(Player_CanSpecialSummon, side) == 0) return 0;
            side = effect->player;
            if (CALL(Field_CountFreeZones, side) == 0) return 0;
            side = effect->player;
            if (PLACE_OF(side, PLACE_ITSELF)->normal_summoned) return 0;
            uint32_t card = CALL(Card_Kind, effect->id);
            side = effect->player;
            return CALL(Selection_Build, side, card, 0) ? 0x7f : 0;
        }
        }
    }

    uint32_t side = effect->player;
    CALL(Player_ChangeFlag, side, PLAYER_FLAG_NO_NORMAL_SUMMON, 1);
    side = effect->player;
    CALL(Player_ChangeFlag, side, PLAYER_FLAG_NO_SPECIAL_SUMMON, 1);
    return 0;
}

/* Special summons the monster in its targets back from the graveyard */
GAME_FN(0x58e4e0, CDECLCALL, uint16_t, Run_Chimera, (Effect *effect, uint32_t trigger)) {
    if (effect->negated)
        return 0;
    if (Ask_RunStep != KIND_ASSAULT_MERCENARY)
        return 0;
    uint32_t can = CALL(Effect_CanActivate, effect, trigger, 0);
    if (can == 0)
        return 0;
    if (effect->target_count != 2)
        return can & 0xffff0000u;

    Card card;
    card.word = effect->targets[0] | (uint32_t)effect->targets[1] << 16;
    uint32_t *slot = (uint32_t *)(guest_frame() + 8); /* the card word goes where the original can pass its address */
    *slot = card.word;
    if (CALL(Grave_FindCard, card.owner, slot) != 0) {
        uint32_t r = CALL(Summon_SpecialAsk, effect->player, slot, 1, KIND_JUDGE_MAN, KIND_FLAME_SWORDSMAN, card.owner);
        return (r & 0xffff0000u) | KIND_KING_OF_THE_BEASTS;
    }
    return KIND_KING_OF_THE_BEASTS;
}
