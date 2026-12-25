/* More effects that summon or bring cards out */
#include "../../cards.h"
#include "../../types/chain.h"
#include "../../types/cursor.h"
#include "../../types/summon.h"

typedef struct EventSlot EventSlot;

struct EventSlot {
    uint16_t card;    /* 0x00  the card the event is about */
    uint16_t at;      /* 0x02  bit 0 the player, bits 1 to 5 the place */
    uint8_t flags;    /* 0x04 */
};
_Static_assert(offsetof(EventSlot, card) == 0 &&
               offsetof(EventSlot, at) == 2 &&
               offsetof(EventSlot, flags) == 4, "EventSlot");

/* a coin toss */
GAME_FN(0x585540, CDECLCALL, uint16_t, Run_ClawOfHermos, (EventSlot *slot))
{
    if (slot->flags & 4)
        return 0;

    uint32_t step = Ask_RunStep;

    if (step == 0x7f) {   /* the toss has been made */
        uint32_t coin = CALL(Rand_Range, 2);
        uint16_t at = slot->at;
        uint16_t guess = Dialog_Answer;
        uint32_t event = (((coin & 0xffff0000u) | at) << 15) | EVENT_TOSS_COIN;
        CALL(Event_Post, event, guess, coin, (at >> 1) & 0x1f);

        /* the slot and the answer are read again: Event_Post may have changed them */
        uint16_t at_now = slot->at;
        uint16_t answer = Dialog_Answer;
        uint16_t card = slot->card;
        uint32_t guessed_right = (coin == answer);
        CALL(Event_AddLink, at_now & 1, card, TABLE_SPOT(at_now & 1, (at_now >> 1) & 0x1f), (guessed_right << 8) | 0xc);
        return 10;
    }

    if (step == 0x80) {   /* ask the player, or let the computer toss */
        if (COMPUTER(slot->at & 1)) {
            Dialog_Answer = (uint16_t)CALL(Rand_Range, 2);
            return 0x7f;
        }
        CALL(Dialog_SetText, STR(0x38, "Coin-toss Selection:"));
        CALL(Dialog_SetKind, DIALOG_COIN, 0);
        return 0x7f;
    }

    uint32_t offset = step - 0x80;
    uint16_t at = slot->at;
    uint32_t event = (((offset & 0xffff0000u) | at) << 15) | EVENT_SET_EFFECT_READY;
    CALL(Event_Post, event, (at >> 1) & 0x1f, 0, 0);
    return 0;
}

/* Only acts while its card is still in the place the effect names, then posts an event and adds a link */
GAME_FN(0x586290, CDECLCALL, uint32_t, Run_FangOfCritias, (Effect *effect)) {
    uint32_t player = effect->player;
    uint32_t place = effect->place;
    if (PLACE_OF(player, place)->card.id != effect->id)
        return 0;
    CALL(Event_Post, (effect->from << 15) | 0x94, place, 0, 0);
    uint8_t turn = GAME_VAR(uint8_t, ADDR(Duel_Turn));
    uint32_t spot = TABLE_SPOT(player, place);
    uint32_t link = LINK_LASTING_MARK | (uint32_t)(uint8_t)(turn << 1) << 8;
    return CALL(Event_AddLink, player, effect->id, spot, link) & 0xffff0000u;
}

/* Mutant Mindmaster: puts a control mark on itself and its target, then the two monsters swap owners */
GAME_FN(0x586330, CDECLCALL, uint16_t, Run_MutantMindmaster, (Effect *effect)) {
    if (effect->negated)
        return 0;

    uint32_t from = effect->from;
    uint32_t player = from & 1;
    uint32_t place = (from >> 1) & 0x1f;
    Place *here = PLACE_OF(player, place);

    if (here->card.id != effect->id)
        return 0;
    if (!here->face_up)
        return 0;

    uint8_t *frame = (uint8_t *)guest_frame();
    if (CALL(Effect_TargetIsThere, effect, 0, frame + 0x0c) == 0)
        return 0;

    uint32_t target = *(uint32_t *)(frame + 0x0c);
    from = effect->from;                /* read again, the call may have changed it */
    player = from & 1;
    place = (from >> 1) & 0x1f;
    here = PLACE_OF(player, place);
    uint32_t target_player = target & 0xff;
    uint32_t target_place = (target >> 8) & 0xff;

    *(uint32_t *)(frame + 0x18) = target_player;

    if (player == target_player)
        return 0;
    if (here->card.id == 0)
        return 0;

    Place *there = PLACE_OF(target_player, target_place);
    if (there->card.id == 0)
        return 0;

    uint32_t kind = CALL(Card_Kind, effect->id) & 0xffff;
    CALL(Place_PostMarkDrop, player, place, kind, 1);

    kind = CALL(Card_Kind, effect->id) & 0xffff;
    uint32_t first_link = CALL(Place_PostMarkDrop, target_player, target_place, kind, 1);

    *(uint16_t *)(frame + 0x10) = (uint16_t)target_player;

    uint32_t link_from = (first_link & 0xffff0000u) | effect->id;
    uint32_t here_spot = TABLE_SPOT(player, place);
    uint32_t link = CALL(Event_AddLink, player, link_from, here_spot, (target_player << 8) | LINK_CONTROL_MARK);

    uint32_t swap_player = *(uint32_t *)(frame + 0x18);
    uint32_t back_from = (link & 0xffff0000u) | effect->id;
    uint32_t there_spot = (target_place << 8) | *(uint32_t *)(frame + 0x10);
    CALL(Event_AddLink, swap_player, back_from, there_spot, (player << 8) | LINK_CONTROL_MARK);

    CALL(Field_SwapPlaces, player, here_spot, there_spot);
    return 0;
}

/* Ask_RunStep and Ask_RunCount as one word, the count goes up by 0x100 */
#define RUN_WORD GAME_VAR(uint16_t, ADDR(Ask_RunStep))

/* whether the computer plays this player */
#define COMPUTER_PLAYS(player) ((((GAME_VAR(uint32_t, ADDR(Duel_Seats)) >> 1) & 3) >> ((player) & 31)) & 1)

/* targets[0] is the monster to hide, targets[1] and [2] are where the decoys went */
#define TARGET_BYTE(i) (((uint8_t *)effect)[i])

/* Magical Hats: two decoys join a monster from the deck, all face down and shuffled */
GAME_FN(0x587a90, CDECLCALL, uint16_t, Run_MagicalHats, (Effect *effect, uint32_t cause)) {
    if (FIELD(uint8_t, effect, 4) & 4)      /* negated */
        return 0;

    uint16_t word = RUN_WORD;

    uint32_t step = (uint32_t)(word & 0xff) - 0x78;    /* case 0 is step 0x78, the last one 0x80 */
    if (step > 8)
        return 0;

    switch (step) {
    case 0:
        CALL(Event_Post, (uint16_t)(effect->from << 15) | EVENT_SHUFFLE_DECK, 0, 0, 0);
        return 0;

    case 1: {    /* shuffle the three places */
        uint32_t places = (1u << (TARGET_BYTE(0xb) & 31)) | (1u << (TARGET_BYTE(9) & 31)) |
                          (1u << (TARGET_BYTE(7) & 31));
        CALL(Field_ShuffleSetMonsters, effect->from & 1, places);
        return 0x78;
    }

    case 2: {    /* tie both decoys to the card */
        if ((word & 0xff00) < 0x200) {
            uint32_t next = word;
            do {
                CALL(Event_AddLink, effect->from & 1, effect->id,
                     effect->targets[1 + ((next & 0xffff) >> 8)], LINK_MARK);
                uint16_t now = RUN_WORD;
                next = ((now & 0xff00) + 0x100) ^ (now & 0xff);
                RUN_WORD = next;
            } while ((next & 0xff00) < 0x200);
        }
        return 0x79;
    }

    case 3: {    /* put down one decoy */
        if ((word & 0xff00) >= 0x200) {
            CALL(Trigger_Release);
            RUN_WORD &= 0xff;
            return 0x7a;
        }
        uint32_t i = word >> 8;
        uint32_t zone = CALL(Field_FindFreeZone, effect->from & 1);
        uint32_t player = effect->from & 1;
        if (!COMPUTER_PLAYS(player))
            CALL(Selection_FindIndexByNumber, i + 1);
        else
            CALL(Cpu_PickCard, player, effect->id, 0);
        CALL(Event_Post, EVENT_WAIT, 10, 0, 0);
        uint32_t card = CALL(Table_GetEntry);
        CALL(Summon_Special, effect->from & 1, card, 0, 1, 0, PLACE_DECK, effect->from & 1);
        effect->targets[1 + i] = ((zone & 0xff) << 8) | (effect->from & 1);
        uint16_t now = RUN_WORD;
        uint32_t next = ((now & 0xff00) + 0x100) ^ (now & 0xff);
        RUN_WORD = next;
        return 0x7b;
    }

    case 4:      /* turn the monster face down */
        CALL(Trigger_Hold);
        CALL(Monster_TurnFaceDownBy, TARGET_BYTE(6), TARGET_BYTE(7), effect->id);
        RUN_WORD &= 0xff;
        return 0x7b;

    case 5: {    /* pick the decoys */
        uint32_t kind = CALL(Card_Kind, effect->id);
        CALL(Selection_Open, effect->from & 1, 8, kind & 0xffff, 0);
        return 0x7c;
    }

    case 6:
        CALL(Dialog_SetText, 0x20);
        return 0x7d;

    case 7: {    /* wait for the player to click a monster */
        if ((Input_Pressed & 0x102) != 0)
            return 0x80;
        uint32_t clicked = CALL(Pick_ClickedOn, 0xf0);
        uint32_t player = Cursor_Player;
        if (clicked != 0) {
            uint32_t place = Cursor_Index + Cursor_Place;
            uint32_t fits = CALL(Effect_IsTarget, effect, Cursor_Player, place);
            if (fits != 0) {
                uint32_t confirmed = CALL(Pick_IsConfirmed);
                if (confirmed != 0) {
                    CALL(Event_Post, (((uint32_t)effect->from << 15) & 0xffff) | EVENT_LOOK_AT_CARD,
                         Cursor_Player & 0xffff, ((Cursor_Index & 0xff) << 8) | (Cursor_Place & 0xff), 0);
                    effect->targets[0] = ((place & 0xff) << 8) | (player & 0xff);
                    return 0x7e;
                }
            }
        }
        return 0x7f;
    }

    case 8: {
        uint32_t usable = CALL(Effect_CanActivate, effect, cause, 0);
        if (usable != 0) {
            if (!COMPUTER_PLAYS(effect->from & 1)) {
                CALL(Dialog_SetText, 0x7c);
                return 0x7f;
            }
            /* the computer: the first monster from the one under attack on */
            uint32_t place = (Battle_State >> 11) & 7;
            uint32_t fits = CALL(Effect_IsTarget, effect, effect->from & 1, place);
            while (fits == 0) {
                place = (place + 1) % 5;
                fits = CALL(Effect_IsTarget, effect, effect->from & 1, place);
            }
            uint32_t high = (place & 0xff) << 8;
            CALL(Event_Post, ((uint32_t)effect->from << 15) | EVENT_LOOK_AT_CARD, effect->from & 1, high, 0);
            effect->targets[0] = (effect->from & 1) | high;
            return 0x7c;
        }
        return 0;
    }
    }
    return 0;
}

/* the upper half of Ask_RunStep, read as the whole word: whose turn to draw it is */
static inline uint32_t MorphingJar_Player(void) { return GAME_VAR(uint16_t, ADDR(Ask_RunStep)) >> 8; }

/* Morphing Jar 2: targets[player] counts the monsters still to come, targets[2 + player] the places they took */
GAME_FN(0x58c490, CDECLCALL, uint16_t, Run_MorphingJar2, (Effect *effect)) {
    if (effect->negated)
        return 0;

    switch (GAME_VAR(uint16_t, ADDR(Ask_RunStep)) & 0xff) {
    case 0x78: {
        for (uint32_t i = 0; i < 2; i++) {
            uint32_t player = (Duel_Phase & 1) ^ i;
            CALL(Field_ShuffleSetMonsters, player, effect->targets[2 + player]);
        }
        CALL(Trigger_Release);
        return 0;
    }

    case 0x7c: {
        uint32_t player = MorphingJar_Player();
        CALL(Deck_DiscardTop, player, 1, player != effect->player);
    }
    /* fall through */

    case 0x7b: {    /* this player is done: on to the other one */
        if (effect->targets[MorphingJar_Player()] == 0) {
            uint16_t state = GAME_VAR(uint16_t, ADDR(Ask_RunStep));
            uint16_t flipped = (uint16_t)(0x100 - (state & 0xff00));    /* the other player in the upper half */
            uint16_t new_state = (uint16_t)(flipped | (state & 0xff));
            uint8_t next = (uint8_t)(flipped >> 8);
            GAME_VAR(uint16_t, ADDR(Ask_RunStep)) = new_state;
            Ask_RunCount = next;
            uint32_t other_turn = next != (Duel_Phase & 1);
            GAME_VAR(uint16_t, ADDR(Ask_RunStep)) = new_state;
            return other_turn ? 0x7e : 0x78;
        }
        return 0x7e;
    }

    case 0x7d: {    /* special summon the monster that came off the deck */
        Card card;
        card.word = Run_Card;
        uint32_t owner = card.owner;
        uint32_t id = card.id;
        uint32_t player = MorphingJar_Player();
        uint32_t only_special = CALL(Card_IsSpecialSummonOnly, id);
        CALL(Summon_Special, owner, &Run_Card, only_special, 1, 0, PLACE_DECK, player);
        uint32_t zone = CALL(Field_FindFreeZone, owner);
        effect->targets[2 + owner] |= (uint16_t)(1u << (zone & 0x1f));
        return 0x7b;
    }

    case 0x7e: {    /* turn up the top card of the deck */
        uint32_t player = MorphingJar_Player();
        /* deck_count, read together with hand_count */
        if ((FIELD(uint16_t, &PLAYER_OF(player)->hand_count, 0) & 0xff00) == 0 || effect->targets[player] == 0)
            return 0x7b;

        Card *top = &PLAYER_OF(player)->deck[0];
        uint32_t id = top->id;
        uint32_t owner = top->owner;
        CALL(Event_ShowFlip, player, id);
        if (CALL(Hand_IsParasite, player, top) == 0) {
            uint32_t kind = CALL(Card_Kind, id);
            CALL(Event_Post, EVENT_OF(player, EVENT_SHOW_TOP_CARD), kind, PLACE_DECK, 0);
        }
        CALL(Event_Post, EVENT_OF(player, EVENT_WAIT), 30, 0, 0);

        if (CALL(Card_IsMonster, id) != 0) {
            effect->targets[player] -= 1;
            if ((uint16_t)CALL(Card_Level, id) < 5
                && CALL(Player_CanSummonSpecially, player, id) != 0
                && (int32_t)CALL(Field_CountFreeZones, owner) > 0
                && (GAME_VAR(uint32_t, ADDR(Ask_CostStep)) >> owner & 1) != 0) {
                CALL(Card_Copy, &Run_Card, top);
                return 0x7d;
            }
        }
        return 0x7c;
    }

    case 0x7f: {    /* start over with the turn player's deck */
        uint16_t state = GAME_VAR(uint16_t, ADDR(Ask_RunStep));
        GAME_VAR(uint16_t, ADDR(Ask_RunStep)) = (uint16_t)((Duel_Phase & 1) << 8 | (state & 0xff));
        effect->targets[2] = 0;
        effect->targets[3] = 0;
        /* bit n of Ask_CostStep: player n can special summon */
        uint8_t can_summon0 = (uint8_t)CALL(Player_CanSpecialSummon, 0);
        uint16_t can_summon1 = (uint16_t)CALL(Player_CanSpecialSummon, 1);
        /* the xor of the low byte with itself leaves can_summon0 there */
        uint16_t both = (uint16_t)(can_summon0 ^ GAME_VAR(uint8_t, ADDR(Ask_CostStep)) ^ Ask_CostStep);
        uint16_t target = GAME_VAR(uint16_t, ADDR(Ask_TargetStep));
        both |= (uint16_t)((can_summon1 & 0x7f) << 1);
        GAME_VAR(uint32_t, ADDR(Ask_CostStep)) = (uint32_t)target << 16 | both;
        CALL(Trigger_Hold);
        return 0x7e;
    }

    case 0x80: {  /* count the monsters, then send them all back */
        effect->targets[0] = 0;
        effect->targets[1] = 0;
        /* per owner, the monsters that should come out of the deck again: no fusions or tokens */
        for (uint32_t player = 0; player < 2; player++) {
            for (uint32_t place = PLACE_MONSTER; place < 5; place++) {
                Card card = PLACE_OF(player, place)->card;
                if (CALL(Card_IsMonster, card.id) == 0)
                    continue;
                if ((uint16_t)CALL(Card_Kind, card.id) >= KIND_INSECT_MONSTER_TOKEN
                    && (uint16_t)CALL(Card_Kind, card.id) <= KIND_SLIME_TOKEN)
                    continue;
                if (CALL(Card_IsFusion, card.id) == 0)
                    effect->targets[card.owner] += 1;
            }
        }
        CALL(Field_ReturnToDeckBy, effect, 0x1f001f);
        for (uint32_t i = 0; i < 2; i++) {
            uint32_t player = (Duel_Phase & 1) ^ i;
            if (effect->targets[player] != 0)
                CALL(Event_Post, EVENT_OF(player, EVENT_SHUFFLE_DECK), 1, 0, 0);
        }
        return 0x7f;
    }

    default:
        return 0;
    }
}

/* Soul Exchange: this turn the player may tribute one of the other player's monsters, but not attack */
GAME_FN(0x58e160, CDECLCALL, uint32_t, Run_SoulExchange, (Effect *effect)) {
    uint32_t spot = CALL(Effect_GetTarget, effect, 0);
    uint32_t player = spot & 0xff;
    uint32_t place = (spot >> 8) & 0xff;
    uint8_t *spill = (uint8_t *)guest_frame() + 0xc; /* the original spills the player over its stack argument */
    *(uint32_t *)spill = player;

    if (CALL(Effect_GetsPastBigShieldGardna, effect, player, place) == 0)
        return 0;

    uint32_t changed = CALL(Player_ChangeFlag, effect->player, PLAYER_FLAG_NO_BATTLE, 1);
    if (effect->negated)
        return changed & 0xffff0000u;

    if (CALL(Effect_TargetIsThere, effect, 0, 0) == 0)
        return 0;

    uint32_t from = effect->player;
    uint32_t link = LINK_MARK | from << 8;
    uint32_t r = CALL(Event_AddLink, from, effect->id, TABLE_SPOT(spill[0], place), link);
    return r & 0xffff0000u;
}

/* Multiply: its controller special summons a Kuriboh token */
GAME_FN(0x58e2f0, CDECLCALL, uint16_t, Run_Multiply, (Effect *effect)) {
    if (effect->negated) {
        return 0;
    }

    uint32_t player = effect->player;
    if (CALL(Player_CanSpecialSummon, player) == 0) {
        return 0;
    }

    uint8_t step = CHAIN_STATE.run_step;
    if (step == 0x7e) {
        CALL(Trigger_Release);
        return 0;
    }
    if (step == 0x80) {
        CALL(Trigger_Hold);
        return 0x7f;
    }
    if (step != 0x7f) {
        return 0;
    }

    if (CALL(Field_CountFreeZones, player) == 0) {
        return 0x7e;
    }

    Card token;
    token.word = (player << 12) | (CALL(Card_FromKind, KIND_KURIBOH_TOKEN) & 0xfff);
    CALL(Summon_Special, player, &token.word, 1, 1, 1, 0, 0, KIND_KURIBOH_TOKEN);
    return 0x7f;
}

static inline uint32_t Scapegoat_Player(const Effect *effect)
{
    return *(const volatile uint8_t *)((const uint8_t *)effect + 2) & 1;
}

/* Scapegoat: summons sheep tokens while there is room, then allows no other summon this turn */
GAME_FN(0x58e670, CDECLCALL, uint32_t, Run_Scapegoat, (Effect *effect)) {
    if (!effect->negated) {
        uint32_t step = *(volatile uint8_t *)&Ask_RunStep;
        if (step >= 0x7c && step <= 0x80) {
            if (step == 0x7c) {
                CALL(Trigger_Release);
                goto done;
            }
                if (step == 0x80) {
                    int32_t free_zones = CALL(Field_CountFreeZones, Scapegoat_Player(effect));
                    if (free_zones < 4)
                        return free_zones & 0xffff0000u;
                    if (CALL(Player_CanSpecialSummon, Scapegoat_Player(effect)) == 0)
                        return 0;
                    Place *self = &PLAYER_OF(Scapegoat_Player(effect))->places[PLACE_ITSELF];
                    if ((*(volatile uint32_t *)&self->state & 1 << PLAYER_FLAG_SUMMONED) != 0)
                        return 0;
                    CALL(Trigger_Hold);
                }
            if (CALL(Field_CountFreeZones, Scapegoat_Player(effect)) != 0) {
                uint32_t id = CALL(Card_FromKind, KIND_SHEEP_TOKEN);
                uint32_t player = Scapegoat_Player(effect);
                /* the token's card word, passed by address */
                *(uint32_t *)((uint8_t *)guest_frame() + 0x8) = (player << 12) | (id & 0xfff);
                CALL(Summon_Special, player, (uint8_t *)guest_frame() + 0x8, 1, 1, 1, 0, 0);
                return (uint32_t)*(volatile uint8_t *)&Ask_RunStep - 1;
            }
        }
    }

done:
    CALL(Player_ChangeFlag, Scapegoat_Player(effect), PLAYER_FLAG_NO_NORMAL_SUMMON, 1);
    return CALL(Player_ChangeFlag, Scapegoat_Player(effect), PLAYER_FLAG_NO_SPECIAL_SUMMON, 1) & 0xffff0000u;
}

/* Copycat: marks itself with the lasting effect of the face-up card it points at */
GAME_FN(0x58e790, CDECLCALL, uint16_t, Run_Copycat, (Effect *effect))
{
    uint32_t target;
    if (!CALL(Effect_TargetIsThere, effect, 0, &target)) return 0;
    uint32_t player = target & 0xff, place = target >> 8 & 0xff;
    Place *there = PLACE_OF(player, place);
    if (!there->card.id || !there->face_up) return 0;
    CALL(Event_AddLink, effect->player, there->card.id | 0x6000, TABLE_SPOT(effect->player, effect->place), LINK_LASTING_MARK);
    return 0;
}

static inline uint32_t Insect_Player(const Effect *effect) { return FIELD(uint8_t, effect, 2) & 1; }

/* Runs one ask step of Insect Imitation: pick a monster from the deck and special summon it. */
GAME_FN(0x58f1a0, CDECLCALL, uint16_t, Run_InsectImitation, (Effect *effect))
{
    CALL(Table_GetEntry);
    if (effect->negated)
        return 0;

    uint32_t step = Ask_RunStep - 0x7c;
    if (step > 4)
        return 0;

    switch (step) {
    case 0: {
        CALL(Event_Post, EVENT_OF(effect->player, EVENT_SHUFFLE_DECK), 0, 0, 0);
        return 100;
    }
    case 1:
    case 2: {
        uint32_t player = Insect_Player(effect);
        uint32_t card = CALL(Table_GetEntry);
        CALL(Summon_SpecialAsk, player, card, 1, 0, PLACE_DECK, player);
        return 0x7c;
    }
    case 3: {
        CALL(Selection_Open, Insect_Player(effect), 6, KIND_INSECT_IMITATION, effect->targets[0]);
        return 0x7e;
    }
    case 4:
        if (effect->target_count != 1)
            return 0;
        uint32_t player = Insect_Player(effect);
        if (CALL(Player_CanSpecialSummon, player) == 0)
            return 0;
        if (CALL(Field_CountFreeZones, player) == 0)
            return 0;
        if (CALL(Selection_Build, player, KIND_INSECT_IMITATION, effect->targets[0]) == 0)
            return 0;
        /* "Please select a monster from the list that you wish to Special-Summon from your deck" */
        CALL(Dialog_SetText, 0x30);
        return 0x7f;
    }
    return 0;
}

/* Brain Crusher: special summons the monster it names out of a graveyard, face up */
GAME_FN(0x58f9f0, CDECLCALL, uint32_t, Run_BrainCrusher, (Effect *effect)) {
    uint32_t result = CALL(Player_CanSpecialSummon, FIELD(uint8_t, effect, 2) & 1);
    if (result == 0)
        goto done;

    result = CALL(Field_CountFreeZones, FIELD(uint8_t, effect, 2) & 1);
    if (result == 0)
        goto done;

    if (effect->target_count != 1)
        goto done;

    result = CALL(Card_FindLocation, effect->targets[0]);
    if ((result >> 8 & 0xff) != PLACE_GRAVE)
        goto done;

    uint32_t owner = result & 0xff;
    /* the card lies in PLAYERS[owner & 1].grave[result >> 16] */
    uint32_t grave_index = (result >> 16) + (owner & 1) * (sizeof(Player) / 4);
    uint32_t *card = (uint32_t *)(ADDR(Player_Grave) + grave_index * 4u);
    result = CALL(Summon_SpecialAsk, FIELD(uint8_t, effect, 2) & 1, card, 1, HOW_FROM_GRAVE,
                  PLACE_GRAVE, owner);

done:
    return result & 0xffff0000;
}

static inline uint32_t ChosenOne_Player(const Effect *effect) { return FIELD(uint8_t, effect, 2) & 1; }

/* the upper half of Ask_RunStep: which of the three picked cards it is about */
static inline uint32_t ChosenOne_Pick(void) { return GAME_VAR(uint16_t, ADDR(Ask_RunStep)) >> 8; }

/* shows a card of the hand. The upper half of the number is whatever the call before left there */
static inline void ChosenOne_ShowCard(Effect *effect, uint32_t left, uint32_t index) {
    uint32_t number = ((left & 0xffff0000) | effect->from) << 15 | EVENT_LOOK_AT_CARD;
    CALL(Event_Post, number, ChosenOne_Player(effect), (index & 0xff) << 8 | PLACE_HAND, 0);
}

/* The Chosen One: three cards of the hand are picked, the other player chooses one of them at random */
GAME_FN(0x58FA90, CDECLCALL, uint16_t, Run_ChosenOne, (Effect *effect, uint32_t arg2)) {
    if (effect->negated) {
        return 0;
    }

    switch (GAME_VAR(uint16_t, ADDR(Ask_RunStep)) & 0xff) {
    case 0x76: {    /* the chosen card: summoned if it is a monster, else it goes to the graveyard */
        uint32_t index = effect->targets[ChosenOne_Pick()];
        Card *card = (Card *)CALL(Card_At, ChosenOne_Player(effect), PLACE_HAND, index);
        if (CALL(Card_IsMonster, card->id) != 0) {
            CALL(Summon_SpecialAsk, ChosenOne_Player(effect), card, 1, 0, PLACE_HAND, index);
            return 0;
        }
        CALL(Hand_SendToGrave, ChosenOne_Player(effect), card, 0);
        break;
    }

    case 0x77:  /* the other two go to the graveyard, which can move the chosen one down */
        for (uint32_t i = 0; i < 3; i++) {
            if (i == ChosenOne_Pick())
                continue;
            uint32_t card = CALL(Card_At, ChosenOne_Player(effect), PLACE_HAND, effect->targets[i]);
            CALL(Hand_SendToGrave, ChosenOne_Player(effect), card, 0);
            uint32_t pick = ChosenOne_Pick();
            effect->targets[pick] -= effect->targets[i] < effect->targets[pick];
        }
        return 0x76;

    case 0x78: {
        uint32_t index = effect->targets[ChosenOne_Pick()];
        uint32_t id = CALL(Card_IdAt, ChosenOne_Player(effect), PLACE_HAND, index);
        uint32_t name = CALL(Card_Name, id);
        char *text = (char *)guest_frame() + 0xC;
        CALL(Format_ExpandString, text, 0x108, name);
        CALL(Dialog_SetText, text);
        return 0x77;
    }

    case 0x79: {    /* find the card that was chosen from the list and show it */
        uint32_t left = 0;
        for (uint32_t i = 0; i < 3; i++) {
            left = CALL(Card_IdAt, ChosenOne_Player(effect), PLACE_HAND, effect->targets[i]);
            if ((uint16_t)left == Question_Result) {
                uint16_t state = GAME_VAR(uint16_t, ADDR(Ask_RunStep));
                GAME_VAR(uint16_t, ADDR(Ask_RunStep)) = (uint16_t)(i << 8 | (state & 0xff));
                left = 0;
                break;
            }
        }
        ChosenOne_ShowCard(effect, left, effect->targets[ChosenOne_Pick()]);
        return 0x78;
    }

    case 0x7A: {    /* shuffle the three, then the other player chooses */
        uint16_t *last = &effect->targets[2];
        int32_t i = 2;
        do {
            int32_t j = CALL(Rand_Range, i + 1);
            uint16_t swapped = effect->targets[j];
            effect->targets[j] = *last;
            *last = swapped;
            i--;
            last--;
        } while (i > 0);
        CALL(Question_PickFromList, 1 - ChosenOne_Player(effect), effect->id, effect->targets, 3);
        return 0x79;
    }

    case 0x7B: {    /* pick the third card: a second one that is no monster */
        if (CALL(Pick_ClickedOn, 1) == 0)
            return 0x7B;
        Card *clicked = &PLAYER_OF(ChosenOne_Player(effect))->hand[Cursor_Index];
        if (CALL(Card_IsMonster, clicked->id) != 0)
            return 0x7B;
        if (Cursor_Index == effect->targets[1])
            return 0x7B;
        uint32_t confirmed = CALL(Pick_IsConfirmed);
        if (confirmed == 0)
            return 0x7B;
        uint32_t number = ((confirmed & 0xffff0000) | effect->from) << 15 | EVENT_LOOK_AT_CARD;
        uint32_t index = Cursor_Index;
        CALL(Event_Post, number, ChosenOne_Player(effect), (index & 0xff) << 8 | PLACE_HAND, 0);
        effect->targets[2] = (uint16_t)Cursor_Index;
        return 0x7A;
    }

    case 0x7D: {    /* pick a card that is no monster, or cancel to pick the monster again */
        if ((Input_Pressed & 0x102) != 0)
            return 0x7E;
        if (CALL(Pick_ClickedOn, 1) == 0)
            return 0x7D;
        Card *clicked = &PLAYER_OF(ChosenOne_Player(effect))->hand[Cursor_Index];
        if (CALL(Card_IsMonster, clicked->id) != 0)
            return 0x7D;
        uint32_t confirmed = CALL(Pick_IsConfirmed);
        if (confirmed == 0)
            return 0x7D;
        uint32_t number = ((confirmed & 0xffff0000) | effect->from) << 15 | EVENT_LOOK_AT_CARD;
        uint32_t index = Cursor_Index;
        CALL(Event_Post, number, ChosenOne_Player(effect), (index & 0xff) << 8 | PLACE_HAND, 0);
        effect->targets[1] = (uint16_t)Cursor_Index;
        return 0x7B;
    }

    case 0x7E: {
        uint8_t *text = (uint8_t *)guest_frame() + 0xC;
        CALL(Format_PercentD, text, 0x4B, 2);
        CALL(Dialog_SetText, text);
        return 0x7D;
    }

    case 0x7F: {    /* pick the monster */
        if ((Input_Pressed & 0x102) != 0)
            return 0x80;
        if (CALL(Pick_ClickedOn, 1) != 0) {
            Card *clicked = &PLAYER_OF(ChosenOne_Player(effect))->hand[Cursor_Index];
            uint32_t id = clicked->id;
            if (CALL(Card_IsMonster, id) != 0 && CALL(Player_CanSummonSpecially, ChosenOne_Player(effect), id) != 0) {
                uint32_t confirmed = CALL(Pick_IsConfirmed);
                if (confirmed != 0) {
                    uint32_t number = ((confirmed & 0xffff0000) | effect->from) << 15 | EVENT_LOOK_AT_CARD;
        uint32_t index = Cursor_Index;
        CALL(Event_Post, number, ChosenOne_Player(effect), (index & 0xff) << 8 | PLACE_HAND, 0);
                    effect->targets[0] = (uint16_t)Cursor_Index;
                    return 0x7E;
                }
            }
        }
        return 0x7F;
    }

    case 0x80:
        if (CALL(CanUse_ChosenOne, effect, arg2, 0) != 0) {
            CALL(Dialog_SetText, STR(0x49, "Select a @2Monster card@0 from your hand."));
            return 0x7F;
        }
        break;
    }

    return 0;
}

/* Vanity's Fiend: destroys the monsters its effect reaches */
GAME_FN(0x590410, CDECLCALL, uint16_t, Run_VanitysFiend, (Effect *effect)) {
    if (effect->negated) return 0;
    uint32_t places = 0;
    for (uint32_t n = 0; n < 2; n++) {
        uint32_t player = DUEL.phase.player ^ n;
        for (uint32_t place = 0; place < 5; place++)
            if (CALL(Target_VanitysFiend, effect, TABLE_SPOT(player, place)))
                places |= 1u << (player * 16 + place);
    }
    CALL(Field_DestroyBy, effect, places);
    return 0;
}

/* state of the Summoner of Illusions: which player it works for and the card it brings out */
typedef struct {
    uint16_t value;      /* 0x00  the card */
    uint8_t player;      /* 0x02  only the lowest bit is used */
    uint8_t pad_03;      /* 0x03 */
    uint8_t flags;       /* 0x04 */
} StateObj;
_Static_assert(offsetof(StateObj, value) == 0 && offsetof(StateObj, player) == 2 &&
               offsetof(StateObj, flags) == 4, "StateObj");

/* asks the player for a fusion monster to special summon, step by step */
GAME_FN(0x5904b0, CDECLCALL, uint16_t, Run_SummonerOfIllusions, (StateObj *self)) {
    if (self->flags & 4) {
        return 0;
    }

    switch (Ask_RunStep) {
    case 0x7a:
        CALL(Event_AddLink, self->player & 1, self->value,
             Ask_RunCount << 8 | (self->player & 1), 0xc);
        return 0x78;

    case 0x7b:
    case 0x7c: {
        Ask_RunCount = (uint8_t)CALL(Field_FindFreeZone, self->player & 1);
        uint32_t side = self->player & 1;
        uint32_t entry = CALL(Table_GetEntry);
        CALL(Summon_SpecialAsk, self->player & 1, entry, 1, 0, 0xc, side);
        return 0x7a;
    }

    case 0x7d: {
        uint32_t kind = CALL(Card_Kind, self->value);
        CALL(Selection_Open, self->player & 1, 6, kind & 0xffff, 0);
        return 0x7c;
    }

    case 0x80:
        if (CALL(Player_CanSpecialSummon, self->player & 1) != 0) {
            if (CALL(Field_CountFreeZones, self->player & 1) != 0) {
                uint32_t kind = CALL(Card_Kind, self->value);
                if (CALL(Selection_Build, self->player & 1, kind, 0) != 0) {
                    uint32_t player = self->player & 1;
                    uint32_t seats = GAME_VAR(uint32_t, ADDR(Duel_Seats));
                    if (((seats >> 1 & 3) >> player) & 1) {   /* the computer plays this player */
                        CALL(Cpu_PickCard, player, self->value, 0);
                        return 0x7c;
                    }
                    CALL(Dialog_SetText, 0x1a);
                    return 0x7d;
                }
            }
        }
        break;
    }

    return 0;
}

GAME_FN(0x5906b0, CDECLCALL, uint16_t, Run_DarkNecrofear, (Effect *effect)) {
    if ((int)CALL(Grave_FindCopy, effect->player, effect->serial) < 0 ||
        CALL(Field_FindFreeSpellZone, effect->player) == ~0u)
        return 0;
    if (!CALL(Effect_TargetIsThere, effect, 0, 0)) return 0;

    uint32_t spot = CALL(Effect_GetTarget, effect, 0);
    uint32_t player = spot & 0xff;
    uint32_t place = spot >> 8 & 0xff;
    if (player == effect->player) return 0;

    Place *target = PLACE_OF(player, place);
    if (!target->card.id || !target->face_up) return 0;

    uint32_t to = CALL(Field_FindFreeSpellZone, effect->player);
    CALL(Event_PutOnField, effect->player, PLACE_GRAVE, effect->serial, effect->player, to, 1, 0);
    CALL(Place_LinkEquip, effect->player, TABLE_SPOT(effect->player, to & 0xff), TABLE_SPOT(player, place));
    return 0;
}

/* Gilasaurus: asks to special summon itself from the graveyard */
GAME_FN(0x590870, CDECLCALL, uint16_t, Run_Gilasaurus, (Effect *effect))
{
    if (FIELD(uint8_t, effect, 4) & 4)
        return 0;

    uint8_t step = Ask_RunStep;
    if (step == 0x7e) {
        uint32_t picked = ((uint32_t)Question_Result2 << 16) | (uint32_t)Question_Result;
        uint32_t *picked_slot = (uint32_t *)((uint8_t *)guest_frame() + 8);
        uint32_t player = 1 - (FIELD(uint8_t, effect, 2) & 1);
        *picked_slot = picked;
        uint32_t r = CALL(Summon_SpecialAsk, player, picked_slot, 1, HOW_FROM_GRAVE, 0xe, player);
        return (r & 0xffff0000) | 0x7d;
    }
    if (step == 0x7f) {
        if (Question_Result == 0)
            return 0;
        uint32_t player = 1 - (FIELD(uint8_t, effect, 2) & 1);
        uint32_t r = CALL(Question_SummonFromGrave, player, effect->id, 0);
        return (r & 0xffff0000) | 0x7e;
    }
    if (step == 0x80) {
        uint32_t player = 1 - (FIELD(uint8_t, effect, 2) & 1);
        if (CALL(Selection_Build, player, KIND_GILASAURUS, 0) == 0)
            return 0;
        if (CALL(Field_CountFreeZones, player) == 0)
            return 0;
        if (CALL(Player_CanSpecialSummon, player) == 0)
            return 0;
        uint32_t r = CALL(Question_YesNo, player, KIND_GILASAURUS);
        return (r & 0xffff0000) | 0x7f;
    }
    return ((uint32_t)step - 0x80) & 0xffff0000;
}

/* Destroys the other monsters on the same player's side. */
GAME_FN(0x590b60, CDECLCALL, uint16_t, Run_LastWarrior, (Effect *effect)) {
    uint32_t side = effect->player << 4;
    uint32_t place_bit = (effect->place + side) & 31;
    CALL(Field_DestroyBy, effect, (0x1f << side) & ~(1u << place_bit));
    return 0;
}

/* DeFusion: the fusion monster returns to the deck, then its material monsters can be special summoned one by one */
GAME_FN(0x5914a0, CDECLCALL, uint16_t, Run_DeFusion, (Effect *effect)) {
    uint32_t target = CALL(Effect_GetTarget, effect, 0);

    if (effect->negated)
        return 0;
    switch (Ask_RunStep) {
    case 0x7c:
        CALL(Trigger_Release);
        return 0;
    case 0x7d: {
        /* ask for the next material; the byte above Ask_RunStep counts the ones summoned so far */
        int32_t materials = (int32_t)CALL(Fusion_CountMaterials, effect->targets[1]);
        uint32_t player = effect->player;
        uint32_t summoned = GAME_VAR(uint16_t, ADDR(Ask_RunStep)) >> 8;
        CALL(Summon_SpecialAsk, player, &SELECTION.cards[summoned], 1, 0x20, 0xe, player);
        uint32_t word = GAME_VAR(uint16_t, ADDR(Ask_RunStep));
        word = ((word & 0xff00) + 0x100) ^ Ask_RunStep;
        GAME_VAR(uint16_t, ADDR(Ask_RunStep)) = (uint16_t)word;
        return (int32_t)((word & 0xffff) >> 8) < materials ? 0x7d : 0x7c;
    }
    case 0x7e:
        if (Dialog_Answer == 0)
            return 0;
        GAME_VAR(uint16_t, ADDR(Ask_RunStep)) &= 0xff;   /* forget the materials summoned */
        CALL(Trigger_Hold);
        return 0x7d;
    case 0x7f: {
        /* can the materials come back at all? */
        int32_t materials = (int32_t)CALL(Fusion_CountMaterials, effect->targets[1]);
        if (CALL(Player_CanSpecialSummon, effect->player) == 0)
            return 0;
        if ((int32_t)CALL(Field_CountFreeZones, effect->player) < materials)
            return 0;
        if ((int32_t)CALL(Selection_Build, effect->player, KIND_DE_FUSION, effect->targets[1]) != materials)
            return 0;
        if (IS_COMPUTER(effect->player)) {
            Dialog_Answer = 1;
            return 0x7e;
        }
        CALL(Dialog_SetText, STR(0x59,
            "Do you wish to @3Special Summon@0 a @2Fusion material monster@0 to the @2Field@0"));
        CALL(Dialog_SetKind, DIALOG_YES_NO, 0);
        return 0x7e;
    }
    case 0x80: {
        uint32_t player = target & 0xff;
        uint32_t place = (target >> 8) & 0xff;
        if (CALL(Effect_TargetIsThere, effect, 0, 0) == 0)
            return 0;
        if (CALL(Target_DeFusion, effect, target) == 0)
            return 0;
        Card *card = &PLACE_OF(player, place)->card;
        effect->targets[1] = card->id;
        CALL(Place_ReturnToDeckBy, effect, player, place);
        if (effect->player != card->owner)
            return 0;
        return CALL(Card_CanBeRevived, card) ? 0x7f : 0;
    }
    default:
        return 0;
    }
}

/* Fusion Gate runs like Polymerization as long as its own card is still in its place */
GAME_FN(0x5916e0, CDECLCALL, uint16_t, Run_FusionGate, (uint8_t *card, uint32_t link)) {
    if ((EFFECT_AT(card) & 0x3000) != 0x1000)
        return CALL(Run_FieldCard, card, link);
    if (ID(PLACE(OWNER(card), EFFECT_AT(card) >> 1 & 0x1f)) != EFFECT_ID(card))
        return 0;
    return CALL(Run_Polymerization, card, link);
}
