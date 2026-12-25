/* Asking a player for an effect's targets */
#include "../../cards.h"
#include "../../types/chain.h"
#include "../../types/cursor.h"

static uint32_t ShowCardMsg(uint32_t id) {
    return CALL(Dialog_SetText, id);
}

/* the line that asks for this card's target */
GAME_FN(0x592bb0, CDECLCALL, uint32_t, Dialog_AskTarget, (const uint16_t *code)) {
    uint16_t kind = (uint16_t)CALL(Card_Kind, *code);

    switch (kind) {
    case 0x43a: return ShowCardMsg(0x87);
    case KIND_BARREL_DRAGON:
    case KIND_DREAM_CLOWN: return ShowCardMsg(0x62);
    case KIND_TRAP_MASTER:
    case KIND_TOY_MAGICIAN: return ShowCardMsg(0x5f);
    case KIND_CRASS_CLOWN: return ShowCardMsg(0x61);
    case KIND_STOP_DEFENSE: return ShowCardMsg(0x66);
    case KIND_SPELLBINDING_CIRCLE:
    case KIND_DARK_EYES_ILLUSIONIST:
    case 0x4dc:
    case 0x534: return ShowCardMsg(100);
    case KIND_BROTHERHOOD_OF_THE_FIRE_FIST_GORILLA:
    case 0x3f1: return ShowCardMsg(0x6b);
    case KIND_DARK_MAGICIAN_KNIGHT: {
        char buf[256];
        CALL(Format_ExpandString, buf, 0x6c, 0x1f5);
        return CALL(Dialog_SetText, buf);
    }
    case KIND_OLD_VINDICTIVE_MAGICIAN:
    case 0x3ff:
    case 0x4bb:
    case 0x515: return ShowCardMsg(0x6d);
    case KIND_EVILSWARM_HRAESVELG: return ShowCardMsg(0x6e);
    case KIND_MILLA_THE_TEMPORAL_MAGICIAN: return ShowCardMsg(0x70);
    case KIND_MUTANT_MINDMASTER: return ShowCardMsg(0x76);
    case KIND_ACID_TRAP_HOLE: return ShowCardMsg(0x7a);
    case KIND_RELINQUISHED:
    case 0x536: return ShowCardMsg(0x63);
    case 0x3ab:
    case 0x5ab: return ShowCardMsg(0x7b);
    case 0x3de: return ShowCardMsg(0x80);
    case 0x3ec: return ShowCardMsg(0x81);
    case 0x3f7:
    case 0x433:
    case 0x5fe: return ShowCardMsg(0x85);
    case 0x3f8:
    case 0x434: return ShowCardMsg(0x86);
    case 0x403: return ShowCardMsg(0x77);
    case 0x413: return ShowCardMsg(0x88);
    case 0x42c:
    case 0x5ea: return ShowCardMsg(0x78);
    case 0x430: return ShowCardMsg(0x89);
    case 0x437:
    case 0x46e:
    case 0x46f: return ShowCardMsg(0x8d);
    case 0x446: return ShowCardMsg(0x8e);
    case 0x485: return ShowCardMsg(0x8f);
    case 0x486: return ShowCardMsg(0x90);
    case 0x4c4: return ShowCardMsg(0x96);
    case 0x4de: return ShowCardMsg(0x44);
    case 0x4e0: {
        char buf1[256];
        char buf2[256];
        uint32_t name = CALL(Card_Name, CALL(Card_FromKind, KIND_SUMMONED_SKULL));
        CALL(Format_ExpandString, buf2, 0x97, name);
        CALL(Format_ExpandString, buf1, buf2, 0x207);
        return CALL(Dialog_SetText, buf1);
    }
    case 0x4e7: {
        char buf[256];
        CALL(Format_ExpandString, buf, 0x98, 0x1fb);
        return CALL(Dialog_SetText, buf);
    }
    case 0x524: return ShowCardMsg(0x7d);
    case 0x527: return ShowCardMsg(0x7e);
    case 0x539: return ShowCardMsg(0x9d);
    case 0x589: return ShowCardMsg(0x9e);
    case 0x594: {
        char buf[256];
        uint32_t name = CALL(Card_Name, CALL(Card_FromKind, 0x57d));
        CALL(Format_ExpandString, buf, 0x99, name);
        return CALL(Dialog_SetText, buf);
    }
    case 0x5ed:
    case 0x5ef: return ShowCardMsg(0x57);
    case 0x5f9: return ShowCardMsg(0xa3);
    case 0x603: return ShowCardMsg(0xa6);
    case 0x609: return ShowCardMsg(0xa7);
    case 0x60a: return ShowCardMsg(0xa8);
    default: return ShowCardMsg(0x6f);
    }
}

/* the usual question for one target */
GAME_FN(0x593440, CDECLCALL, uint32_t, Ask_PickTarget, (Effect *effect, Effect *cause)) {
    uint8_t state = Ask_TargetStep;

    if (state == 0) {
        effect->target_count = 0;
        if (CALL(Effect_CountTargets, effect) == 0)
            return 1;
        CALL(Dialog_AskTarget, effect, cause);
        uint8_t cur = Ask_TargetStep;
        GAME_VAR(uint16_t, ADDR(Ask_TargetStep)) ^= (uint16_t)(uint8_t)((cur + 1) ^ cur);
        return 0;
    }

    if (state != 1)
        return 1;

    CALL(Hint_WrongTarget);
    if (CALL(Cursor_IsOnCard) != 0) {
        uint32_t place = Cursor_Place;
        if ((int32_t)place <= PLACE_FIELD) {
            uint32_t index = Cursor_Index;
            uint32_t player = Cursor_Player;
            uint32_t spot = index + place;
            if (CALL(Effect_IsTarget, effect, player, spot) != 0 &&
                CALL(Ask_ConfirmTarget, effect, player, spot) != 0)
                return 1;
        }
    }

    if (Input_Pressed & INPUT_CANCEL) {
        uint8_t cur = Ask_TargetStep;
        GAME_VAR(uint16_t, ADDR(Ask_TargetStep)) ^= (uint16_t)(uint8_t)((cur - 1) ^ cur);
    }
    return 0;
}

/* Picks a card of a graveyard as the effect's target: the computer at once, a player in three steps */
GAME_FN(0x593530, CDECLCALL, uint32_t, Ask_GraveCard, (Effect *effect)) {
    uint32_t seats = Duel_Seats;
    uint32_t computer = (seats >> 1) & 3;
    uint32_t from = effect->from;
    if ((computer >> (from & 1)) & 1) {
        uint32_t id = effect->id;
        effect->target_count = 0;
        int32_t pick = (int32_t)CALL(Cpu_PickCard, from & 1, id, 0);
        if (pick >= 0) {
            uint32_t *chosen = (uint32_t *)ADDR(Selection_Cards) + pick;
            uint32_t word = *chosen;
            uint32_t owner = (word >> 12) & 1;
            uint32_t event = owner ? 0x8000 : 0;
            uint32_t serial = Card_Serial(word);
            uint32_t kind = CALL(Card_Kind, *(uint16_t *)chosen & 0xfff, serial, 0);
            CALL(Event_Post, event | EVENT_SHOW_GRAVE_CARD, kind, serial, 0);
            event |= EVENT_LOOK_AT_CARD;
            CALL(Event_Post, event, owner, PLACE_GRAVE, 0);
            CALL(Effect_PushTarget, effect, *(uint16_t *)chosen);
            CALL(Effect_PushTarget, effect, *chosen >> 16);
        }
        return 1;
    }

    uint32_t step = Ask_TargetStep;
    if (step == 0) {
        uint32_t id = effect->id;
        effect->target_count = 0;
        uint32_t kind = CALL(Card_Kind, id);
        if (CALL(Selection_Build, (uint32_t)effect->from & 1, kind, 0) == 0)
            return 1;
        CALL(Dialog_SetText, 0x5e);
    } else if (step == 1) {
        uint32_t kind = CALL(Card_Kind, effect->id);
        CALL(Selection_Open, (uint32_t)effect->from & 1, 6, kind & 0xffff, 0);
    } else {
        uint32_t copy = ((Card *)CALL(Table_GetEntry))->copy;
        uint32_t serial = ((Card *)CALL(Table_GetEntry))->owner + copy * 2;
        uint32_t kind = CALL(Card_Kind, *(uint16_t *)CALL(Table_GetEntry) & 0xfff);
        uint32_t word = *(uint32_t *)CALL(Table_GetEntry);
        CALL(Event_Post, (word >> 12) << 15 | EVENT_SHOW_GRAVE_CARD, kind, serial, 0);
        uint32_t entry = CALL(Table_GetEntry);
        uint32_t owner = ((Card *)entry)->owner;
        CALL(Event_Post, (entry & 0xffff0000u) | (((uint32_t)effect->from << 15) & 0x8000) | EVENT_LOOK_AT_CARD,
             owner, PLACE_GRAVE, 0);
        uint32_t *target = (uint32_t *)CALL(Table_GetEntry);
        CALL(Effect_PushTarget, effect, *(uint16_t *)target);
        CALL(Effect_PushTarget, effect, *target >> 16);
        return 1;
    }

    uint32_t asked = Ask_TargetStep;
    GAME_VAR(uint16_t, ADDR(Ask_TargetStep)) ^= (uint16_t)((((asked + 1) & 0xff) ^ asked) & 0xff);
    return 0;
}

static uint32_t Computer_Plays(uint32_t player)
{
    return ((Duel_Seats >> 1) & 3) >> (player & 1) & 1;
}

/* the step is the low byte, but the whole word is written */
static void Ask_MoveStep(uint8_t step, int by)
{
    GAME_VAR(uint16_t, ADDR(Ask_TargetStep)) ^= (uint16_t)(uint8_t)((uint8_t)(step + by) ^ step);
}

/* Waits until this Chimera was destroyed in battle or left the table, then asks whether to use it */
GAME_FN(0x593740, CDECLCALL, uint32_t, Ask_Chimera, (volatile Effect *effect, uint32_t arg2)) {
    uint8_t step = GAME_VAR(uint16_t, ADDR(Ask_TargetStep));

    if (step != 0) {
        if (step != 1) {
            /* the later steps belong to the grave card question this one hands over to */
            Ask_MoveStep(step, -2);
            if (CALL(Ask_GraveCard, effect, arg2) != 0)
                return 1;
            Ask_MoveStep(GAME_VAR(uint16_t, ADDR(Ask_TargetStep)), 2);
            return 0;
        }
        if (Dialog_Answer == 0)
            return 0xffffffff;
        GAME_VAR(uint16_t, ADDR(Ask_TargetStep)) ^= (uint16_t)(uint8_t)((uint8_t)(step + 1) ^ step);
        return 0;
    }

    uint32_t found = 0;
    uint32_t i = 0;
    if ((Trigger_State & 0x7f00) != 0) {
        do {
            uint8_t answered = *(volatile uint8_t *)(ADDR(Trigger_Kinds) + i);
            effect->from = (uint16_t)((effect->from & 0xf03f) | (uint16_t)((answered & 0x3f) << 6));
            uint8_t kind = *(volatile uint8_t *)(ADDR(Trigger_Kinds) + i);
            if (kind == TRIGGER_DESTROYED_IN_BATTLE || kind == TRIGGER_LEFT_TABLE) {
                uint32_t serial = *(volatile uint32_t *)(ADDR(Trigger_Places) + i * 4) & 0xff;
                uint32_t id = CALL(Card_IdFromSerial, serial);
                if ((uint32_t)effect->id == id)
                    found = 1;
            }
            i++;
        } while ((int32_t)i < (int32_t)((Trigger_State >> 8) & 0x7f));
    }

    if (found != 0) {
        if (!Computer_Plays(FIELD(volatile uint8_t, effect, 2))) {
            CALL(Dialog_SetText, 0x2f);
            CALL(Dialog_SetKind, DIALOG_YES_NO, 0);
        } else {
            Dialog_Answer = 1;
        }
        Ask_MoveStep(GAME_VAR(uint16_t, ADDR(Ask_TargetStep)), 1);
        return 0;
    }

    if (!Computer_Plays(FIELD(volatile uint8_t, effect, 2)))
        CALL(Dialog_SetText, 0x107);
    return 0xffffffff;
}

GAME_FN(0x5938d0, CDECLCALL, uint32_t, Ask_CatapultTurtle, (uint8_t *obj)) {
    uint8_t state = Ask_TargetStep;

    if (state == 0) {
        uint32_t mode = obj[2] & 1u;
        (void)CALL(Question_Tribute, mode, 0xffffu, 0u);

        uint8_t cur = Ask_TargetStep;
        uint8_t diff = (uint8_t)((uint8_t)(cur + 1) ^ cur);
        GAME_VAR(uint16_t, ADDR(Ask_TargetStep)) ^= (uint16_t)diff;
        return 0;
    }

    if (state == 1) {
        uint16_t value = Question_Result;
        uint32_t lo = (uint8_t)value;
        uint32_t hi = (uint8_t)(value >> 8);

        uint32_t converted = CALL(Monster_Attack, lo, hi);
        uint32_t result = CALL(Half_RoundUp, converted);

        (void)CALL(Place_Tribute, lo, hi);

        FIELD(uint16_t, obj, 4) &= 0x1fffu;
        (void)CALL(Effect_PushTarget, obj, result);
        return 1;
    }

    return 0;
}

/* the computer only looks at the opponent's side */
GAME_FN(0x593970, CDECLCALL, uint32_t, Ask_OpponentsMonster, (Effect *effect, Effect *cause)) {
    uint32_t kind = CALL(Card_Kind, effect->id) & 0xffff;

    if (kind == KIND_BLIZZARD_DRAGON || kind == KIND_SPELLBINDING_CIRCLE ||
        kind == KIND_DARK_EYES_ILLUSIONIST || kind == KIND_RELINQUISHED ||
        kind == KIND_THOUSAND_EYES_RESTRICT) {
        if (PLACE_OF(effect->player, effect->place)->card.id == 0)
            return 1;
    }

    if (IS_COMPUTER(effect->player))
        return CALL(Cpu_AskTarget, effect, cause, 0x5e);
    return CALL(Ask_PickTarget, effect, cause);
}

GAME_FN(0x593a20, CDECLCALL, uint32_t, Ask_EquipTarget, (Effect *effect, uint32_t arg)) {
    if (effect->part == 2 || !CALL(Effect_CountTargets, effect)) return 1;
    if (IS_COMPUTER(effect->player)) return CALL(Cpu_AskTarget, effect, arg, 300);
    if (!ASKED) {
        if (KIND(effect->id) == KIND_MASKED_BEAST_DES_GARDIUS)
            SHOW_NAME(0x100, 0x43, CALL(Card_FromKind, KIND_THE_MASK_OF_REMNANTS));
        else
            SHOW(0x65);
        effect->target_count = 0;
        ASK_STEP(ASKED + 1);
        return 0;
    }
    if (CANCELLED) {
        ASK_STEP(ASKED - 1);
        return 0;
    }

    CALL(Hint_WrongTarget);
    if (!CALL(Pick_ClickedOn, 0xe000e0)) return 0;
    uint32_t player = CURSOR.now.player;
    uint32_t place = CURSOR.now.place + CURSOR.now.index;
    if (!CALL(Target_Equip, effect, TABLE_SPOT(player & 0xff, place & 0xff))) return 0;
    return CALL(Ask_ConfirmTarget, effect, player, place) != 0;
}

GAME_FN(0x593ba0, CDECLCALL, uint32_t, Ask_StopDefense, (Effect *effect, uint32_t arg)) {
    if (IS_COMPUTER(effect->player)) return CALL(Cpu_AskTarget, effect, arg, 0x13f);
    return CALL(Ask_PickTarget, effect, arg);
}

/* Mooyan Curry: the computer recovers its own life points, the player on the screen is asked whose to recover */
GAME_FN(0x593bf0, CDECLCALL, uint32_t, Ask_MooyanCurry, (Effect *effect)) {
    uint8_t seats = Duel_Seats;
    uint32_t computer_players = ((uint32_t)seats >> 1) & 3;
    uint32_t bit_index = effect->player & 1;

    if (computer_players >> bit_index & 1) {
        CALL(Effect_PushTarget, effect, 0);
        return 1;
    }

    uint8_t step = Ask_TargetStep;
    if (step != 0) {
        if (step != 1) return 1;

        /* the answer says which player's life points to recover, seen from the card's owner */
        uint16_t target = (uint16_t)((effect->player & 1) ^ Dialog_Answer);
        CALL(Effect_PushTarget, effect, target);
        Ask_TargetStep = Ask_TargetStep + 1;
        return 0;
    }

    effect->target_count = 0;
    CALL(Dialog_SetText, 0x67);         /* "Whose LP do you wish to recover?" */
    CALL(Dialog_SetKind, DIALOG_TWO_CHOICES, 0);
    Ask_TargetStep = Ask_TargetStep + 1;
    return 0;
}

/* no question, it's always the player who used it */
GAME_FN(0x593ca0, CDECLCALL, uint32_t, Ask_TargetOwner, (Effect *effect)) {
    CALL(Effect_PushTarget, effect, effect->player);
    return 1;
}

/* no question, it's always the other player */
GAME_FN(0x593cc0, CDECLCALL, uint32_t, Ask_TargetOpponent, (Effect *effect)) {
    CALL(Effect_PushTarget, effect, 1u - effect->player);
    return 1;
}

/* step handler for Blast Juggler's target selection */
GAME_FN(0x593cf0, CDECLCALL, uint32_t, Ask_BlastJuggler, (Effect *effect)) {
    if (IS_COMPUTER(effect->from & 1)) {
        effect->target_count = 0;
        if ((int32_t)CALL(Effect_CountTargets, effect) < 2)
            return 1;

        uint32_t count = 0;
        for (int32_t outer = 0; outer < 2; outer++) {
            uint32_t target_player = (effect->from & 1) ^ (outer == 0);
            for (int32_t place = 0; place < 5; place++) {
                uint32_t target = (place << 8) | target_player;
                if (CALL(Target_BlastJuggler, effect, target) != 0) {
                    CALL(Effect_AddTarget, effect, target_player, place);
                    count++;
                    if (count == 2)
                        return 1;
                }
            }
        }
        return 1;
    }

    switch (Ask_TargetStep) {
    case 0:
        effect->target_count = 0;
        if ((int32_t)CALL(Effect_CountTargets, effect) < 2)
            return 1;
        Ask_TargetStep = Ask_TargetStep + 1;
        return 0;
    case 1:
        CALL(Dialog_SetText, 0x69);
        Ask_TargetStep = Ask_TargetStep + 1;
        return 0;
    case 2: {
        if (Input_Pressed & INPUT_CANCEL) {
            Ask_TargetStep = Ask_TargetStep - 1;
            return 0;
        }
        CALL(Hint_WrongTarget);
        if (CALL(Pick_ClickedOn, 0xe000e0) == 0)
            return 0;
        uint32_t player = CURSOR.now.player;
        uint32_t place = CURSOR.now.index + CURSOR.now.place;
        uint32_t target = ((place & 0xff) << 8) | (player & 0xff);
        if (CALL(Target_BlastJuggler, effect, target) == 0)
            return 0;
        if (CALL(Ask_ConfirmTarget, effect, player, place) == 0)
            return 0;
        uint32_t monsters = CALL(Field_CountMonsters, 1);
        monsters += CALL(Field_CountMonsters, 0);
        if (monsters != 1) {
            Ask_TargetStep = Ask_TargetStep + 1;
            return 0;
        }
        return 1;
    }
    case 3:
        CALL(Dialog_SetText, 0x6a);
        Ask_TargetStep = Ask_TargetStep + 1;
        return 0;
    case 4: {
        if (Input_Pressed & INPUT_CANCEL) {
            Ask_TargetStep = Ask_TargetStep - 1;
            return 0;
        }
        CALL(Hint_WrongTarget);
        if (CALL(Pick_ClickedOn, 0xe000e0) == 0)
            return 0;
        uint32_t player = CURSOR.now.player;
        uint32_t place = CURSOR.now.index + CURSOR.now.place;
        uint32_t target = ((place & 0xff) << 8) | (player & 0xff);
        if (CALL(Effect_GetTarget, effect, 0) == target)
            return 0;
        if (CALL(Target_BlastJuggler, effect, target) == 0)
            return 0;
        if (CALL(Ask_ConfirmTarget, effect, player, place) == 0)
            return 0;
        return 1;
    }
    default:
        return 0;
    }
}

/* Handles mode-driven card/hand selection and advances a small state machine; returns 1 when blocked/looped or 0 after state progress */
typedef struct TigerDragonCard {
    uint16_t field_00; /* 0x00 */
    uint8_t  field_02; /* 0x02 */
    uint8_t  field_03; /* 0x03 */
    uint16_t flags;    /* 0x04 */
} TigerDragonCard;
_Static_assert(offsetof(TigerDragonCard, field_02) == 2 && offsetof(TigerDragonCard, flags) == 4, "TigerDragonCard");

static void state_inc(void) {
    uint8_t a = Ask_TargetStep;
    uint8_t d = (uint8_t)((uint8_t)(a + 1) ^ a);
    Ask_TargetStep = (uint8_t)(a ^ d);
}

GAME_FN(0x593f80, CDECLCALL, uint32_t, Ask_TigerDragon, (TigerDragonCard *card, uint32_t param)) {
    uint32_t v = ((uint32_t)Duel_Seats >> 1) & 3u;
    if ((v >> (card->field_02 & 1u)) & 1u) {
        uint32_t count = 0;
        uint32_t outer = 0;
        card->flags = (uint16_t)(card->flags & 0x1fffu);
        do {
            uint32_t suit;
            uint32_t rank;
            if (outer == 0)
                suit = 1u - (uint32_t)(card->field_02 & 1u);
            else
                suit = (uint32_t)(card->field_02 & 1u);
            rank = 5;
            do {
                if (CALL(Effect_IsTarget, (uint16_t *)card, suit, rank) != 0) {
                    CALL(Effect_AddTarget, (uint16_t *)card, suit, rank);
                    count++;
                    if (count == 2)
                        return 1;
                }
                rank++;
            } while (rank <= 10);
            outer++;
        } while (outer < 2);
        return 1;
    }
    {
        uint8_t state = Ask_TargetStep;
        if (state == 0) {
            uint32_t r;
            card->flags = (uint16_t)(card->flags & 0x1fffu);
            r = CALL(CanUse_TigerDragon, card, param, 0);
            if (r == 0)
                return 1;
            {
                uint8_t *buf = (uint8_t *)guest_frame() + 0x14;
                CALL(Format_PercentD, buf, 0x71, 2);
                CALL(Dialog_SetText, buf);
            }
            state_inc();
            return 0;
        }
        if (state == 1) {
            if (Input_Pressed & 0x102u) {
                uint8_t d = (uint8_t)((uint8_t)(state - 1) ^ state);
                Ask_TargetStep = (uint8_t)(state ^ d);
                return 0;
            }
            CALL(Hint_WrongTarget);
            if (CALL(Pick_ClickedOn, 0x20002) == 0)
                return 0;
            {
                uint32_t edi = Cursor_Player;
                uint32_t ebx = Cursor_Index + Cursor_Place;
                if (CALL(Effect_IsTarget, (uint16_t *)card, edi, ebx) == 0)
                    return 0;
                if (CALL(Ask_ConfirmTarget, (uint16_t *)card, edi, ebx) == 0)
                    return 0;
            }
            state_inc();
            return 0;
        }
        if (state == 2) {
            if (Input_Pressed & 0x102u)
                return 0;
            CALL(Hint_WrongTarget);
            if (CALL(Pick_ClickedOn, 0x20002) == 0)
                return 0;
            {
                uint32_t sum = Cursor_Place + Cursor_Index;
                uint32_t ebx = Cursor_Player;
                uint32_t r = CALL(Effect_GetTarget, (uint8_t *)card, 0);
                uint32_t expect = ((sum & 0xffu) << 8) | (ebx & 0xffu);
                if (r == expect)
                    return 0;
                if (CALL(Effect_IsTarget, (uint16_t *)card, ebx, sum) == 0)
                    return 0;
                r = CALL(Ask_ConfirmTarget, (uint16_t *)card, ebx, sum);
                if (r != 0)
                    state_inc();
            }
            return 0;
        }
        return 1;
    }
}

GAME_FN(0x594200, CDECLCALL, int32_t, Ask_PenguinSoldier, (uint16_t *card)) {
    uint32_t sel = card[1] & 1;
    uint32_t v = Duel_Seats;

    if (((((v >> 1) & 3) >> sel) & 1) != 0) {
        uint32_t own_player, own_place, ebx;
        uint32_t tab;
        int32_t edi;
        uint32_t count;

        card[2] &= 0x1fff;
        if (CALL(Effect_CountTargetsOf, card, 1 - sel) == 0)
            return -1;

        own_player = card[1] & 1;
        own_place = (card[1] >> 1) & 0x1f;
        tab = *(uint32_t *)((uint8_t *)ADDR(Place_Card) + own_place * 144 + own_player * 3396);
        ebx = 0;
        if ((tab & 0xfff) == card[0]) {
            CALL(Effect_AddTarget, card, own_player, own_place);
            ebx = 1;
        }
        edi = -1;
        count = 2 - ebx;
        do {
            uint32_t b = card[1] & 1;
            edi = (int32_t)CALL(Cpu_PickBestMonster, b, 1 - b, (uint32_t)edi, 1, 1);
            if (edi > -1) {
                uint32_t b2 = card[1] & 1;
                if (CALL(Effect_IsTarget, card, 1 - b2, (uint32_t)edi) != 0) {
                    uint32_t b3 = card[1] & 1;
                    CALL(Effect_AddTarget, card, 1 - b3, (uint32_t)edi);
                }
            }
            count--;
        } while (count != 0);
        return 1;
    }

    switch (Ask_TargetStep) {
    case 0:
        card[2] &= 0x1fff;
        if (CALL(Effect_CountTargets, card) == 0)
            return -1;
        CALL(Dialog_SetText, 0x73);
        CALL(Dialog_SetKind, 1, 0);
        Ask_TargetStep = (uint8_t)(Ask_TargetStep + 1);
        return 0;
    case 1:
        if (Dialog_Answer == 0)
            return -1;
        if ((Input_Pressed & 0x102) != 0)
            goto dec_state;
        CALL(Hint_WrongTarget);
        if (CALL(Pick_ClickedOn, 0xf000f0) == 0)
            return 0;
        {
            uint32_t u8 = Cursor_Player;
            uint32_t iv = Cursor_Index + Cursor_Place;
            if (CALL(Effect_IsTarget, card, u8, iv) == 0)
                return 0;
            if (CALL(Ask_ConfirmTarget, card, u8, iv) == 0)
                return 0;
        }
        if (CALL(Effect_CountTargets, card) == 1)
            return 1;
        Ask_TargetStep = (uint8_t)(Ask_TargetStep + 1);
        return 0;
    case 2:
        CALL(Dialog_SetText, 0x75);
        CALL(Dialog_SetKind, 1, 0);
        Ask_TargetStep = (uint8_t)(Ask_TargetStep + 1);
        return 0;
    case 3:
        if (Dialog_Answer == 0)
            return 1;
        if ((Input_Pressed & 0x102) != 0)
            goto dec_state;
        CALL(Hint_WrongTarget);
        if (CALL(Pick_ClickedOn, 0xf000f0) == 0)
            return 0;
        {
            uint32_t u8 = Cursor_Player;
            uint32_t iv = Cursor_Index + Cursor_Place;
            uint32_t r = CALL(Effect_GetTarget, card, 0);
            if (r == (((iv & 0xff) << 8) | (u8 & 0xff)))
                return 0;
            if (CALL(Effect_IsTarget, card, u8, iv) == 0)
                return 0;
            if (CALL(Ask_ConfirmTarget, card, u8, iv) == 0)
                return 0;
        }
        return 1;
    default:
        return 0;
    }
dec_state:
    Ask_TargetStep = (uint8_t)(Ask_TargetStep - 1);
    return 0;
}

/* the computer tries the opponent's side first */
GAME_FN(0x5944d0, CDECLCALL, uint64_t, Ask_MonsterEitherSide, (Effect *effect, uint32_t arg)) {
    if (IS_COMPUTER(effect->player))
        return CALL64(Cpu_AskTarget, effect, arg, 500);
    return CALL64(Ask_PickTarget, effect, arg);
}

/* IS_COMPUTER with all four bytes read */
static inline int Kunai_IsComputer(uint32_t player) {
    return (((GAME_VAR(uint32_t, ADDR(Duel_Seats)) >> 1) & 3) >> player & 1) != 0;
}

/* Asking which monster Kunai With Chain is attached to. */
GAME_FN(0x594520, CDECLCALL, uint32_t, Ask_KunaiWithChain, (Effect *effect))
{
    switch (Ask_TargetStep) {
    case 0: {
        /* set when it answers an attack by the other player's monster, which can be targeted */
        int foreign_attacker = 0;

        effect->flags &= 0x1fff;    /* target_count = 0 */
        int32_t targets = CALL(Effect_CountTargets, effect);

        if (effect->index == TRIGGER_ATTACK) {
            uint8_t player = FIELD(uint8_t, effect, 0x10);
            uint32_t place = FIELD(uint8_t, effect, 0x11);
            Place *attacker = PLACE_OF(player, place);
            if (attacker->card.id != 0 && !attacker->defense && CALL(Place_CanBeTargeted, player, place) != 0
                && (effect->from & 1) != player)
                foreign_attacker = 1;
        }

        if (targets < 1) {
            if (foreign_attacker)
                Dialog_Answer = 0;
        } else if (!foreign_attacker) {
            Dialog_Answer = 1;
        } else if (Kunai_IsComputer(effect->from & 1)) {
            Dialog_Answer = 2;
        } else {
            CALL(Dialog_SetText, 0x103);
            CALL(Dialog_SetKind, 3, 0xffffffff);
        }
        break;
    }

    case 1:
        effect->targets[2] = (uint16_t)(Dialog_Answer + 1);
        if (Dialog_Answer == 0)
            return 1;
        break;

    case 2: {
        uint32_t player = effect->from & 1;
        if (Kunai_IsComputer(player)) {
            uint32_t target = CALL(Cpu_PickEquipTarget, effect, player, 0xffffffff, 1);
            CALL(Effect_AddTarget, effect, effect->from & 1, target);
            return 1;
        }
        CALL(Dialog_SetText, 0x79);
        break;
    }

    case 3: {
        if ((Input_Pressed & 0x102) != 0) {
            Ask_TargetStep--;
            return 0;
        }
        CALL(Hint_WrongTarget);
        uint32_t clicked = CALL(Pick_ClickedOn, 0xe0);
        uint32_t player = Cursor_Player;
        if (clicked == 0)
            return 0;
        uint32_t place = Cursor_Index + Cursor_Place;
        if (CALL(Effect_IsTarget, effect, Cursor_Player, place) == 0)
            return 0;
        if (CALL(Ask_ConfirmTarget, effect, player, place) == 0)
            return 0;
        Ask_TargetStep++;
        return 1;
    }

    default:
        return 0;
    }

    Ask_TargetStep++;
    return 0;
}

GAME_FN(0x594780, CDECLCALL, uint32_t, Ask_LevelUp, (Effect *effect, Effect *cause)) {
    if (effect->part == 1) {
        uint32_t attached = CALL(Place_AttachedTo, effect->player, effect->place) & 0xffff;

        CALL(Place_Tribute, effect->player, effect->place);
        CALL(Place_Tribute, attached & 0xff, attached >> 8 & 0xff);
        return 1;
    }

    return CALL(Ask_EquipTarget, effect, cause);
}

GAME_FN(0x594810, CDECLCALL, uint64_t, Ask_RingOfDestruction, (Effect *effect, Effect *cause)) {
    if (IS_COMPUTER(effect->player)) {
        return CALL64(Cpu_AskTarget, effect, cause, 0x3ab);
    }
    return CALL64(Ask_PickTarget, effect, cause);
}

GAME_FN(0x594860, CDECLCALL, uint32_t, Ask_Copycat, (Effect *effect, Effect *cause)) {
    if (IS_COMPUTER(effect->player)) {
        return CALL(Cpu_AskTarget, effect, cause, 0x4de);
    }
    return CALL(Ask_PickTarget, effect, cause);
}

static void Adjust_AskStep(int32_t delta)
{
    uint32_t step_word = GAME_VAR(uint32_t, ADDR(Ask_TargetStep));
    uint8_t old_step = (uint8_t)step_word;
    uint8_t new_step = (uint8_t)(old_step + delta);
    uint8_t changed = new_step ^ old_step;
    GAME_VAR(uint32_t, ADDR(Ask_TargetStep)) = step_word ^ (uint32_t)changed;
}

/* Asks for the target and ATK or DEF bonus of 7 Completed. */
GAME_FN(0x5948b0, CDECLCALL, uint32_t, Ask_SevenCompleted, (Effect *effect, uint32_t link))
{
    if (IS_COMPUTER(effect->player)) {
        CALL(Cpu_AskTarget, effect, link, 0x12c);
        CALL(Effect_PushTarget, effect, 1);
        return 1;
    }

    uint8_t state = Ask_TargetStep;
    switch (state) {
    case 0:
        CALL(Dialog_SetText, 0x65);
        effect->target_count = 0;
        break;
    case 1: {
        if (Input_Pressed & INPUT_CANCEL) {
            Adjust_AskStep(-1);
            return 0;
        }
        CALL(Hint_WrongTarget);
        uint32_t clicked = CALL(Pick_ClickedOn, 0xe000e0);
        uint32_t player = CURSOR.now.player;
        if (clicked == 0) {
            return 0;
        }
        uint32_t place = CURSOR.now.index + CURSOR.now.place;
        uint32_t target = ((uint32_t)(uint8_t)place << 8) | (uint8_t)player;
        if (CALL(Target_Equip, effect, target) == 0) {
            return 0;
        }
        if (CALL(Ask_ConfirmTarget, effect, player, place) == 0) {
            return 0;
        }
        Adjust_AskStep(1);
        return 0;
    }
    case 2:
        CALL(Dialog_SetText, 0x7f);
        CALL(Dialog_SetKind, 2, 0);
        break;
    case 3: {
        uint32_t answer = GAME_VAR(uint32_t, ADDR(Dialog_Answer));
        CALL(Effect_PushTarget, effect, answer + 1);
        return 1;
    }
    default:
        return 0;
    }

    Adjust_AskStep(1);
    return 0;
}
