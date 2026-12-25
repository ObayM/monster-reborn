/* Effects about hands, drawing and the graveyard */
#include "../../cards.h"
#include "../../types/chain.h"
#include "../../types/cursor.h"

/* brings the card a graveyard-retrieval effect picked back to a hand */
GAME_FN(0x584270, CDECLCALL, uint16_t, Run_GraveToHand, (Effect *effect)) {
    if (effect->negated || effect->target_count != 2)
        return 0;

    uint32_t player = effect->player;
    uint32_t card_word = effect->targets[0] | (uint32_t)effect->targets[1] << 16;
    uint32_t *slot = (uint32_t *)((uint8_t *)guest_frame() + 8);
    *slot = card_word;

    uint32_t found = CALL(Grave_FindCopy, player, Card_Serial(card_word));
    if ((int32_t)found < 0)
        return found & 0xffff0000u;

    return CALL(Grave_ToHandBy, effect, effect->player, slot) & 0xffff0000u;
}

/* Robbin Goblin: the other player discards a card at random */
GAME_FN(0x5842e0, CDECLCALL, uint32_t, Run_DiscardRandom, (Effect *effect)) {
    if ((uint16_t)CALL(Card_Kind, effect->id) == KIND_ROBBIN_GOBLIN) {
        Place *place = PLACE_OF(effect->player, effect->place);
        if (place->card.id != effect->id)
            return 0;
    }

    if (effect->part == 1)      /* only the lasting effect asks for the discard */
        return CALL(Question_DiscardRandom, 1 - effect->player, 1, 1) & 0xffff0000u;

    return 0;
}

/* Draws one card for the player the effect belongs to */
GAME_FN(0x5844a0, CDECLCALL, uint32_t, Run_DrawOne, (Effect *effect)) {
    return CALL(Player_Draw, effect->player, 1) & 0xffff0000u;
}

/* sends Polymerization or Super Polymerization from the graveyard to the hand */
GAME_FN(0x585350, CDECLCALL, uint32_t, Run_MonsterEye, (Effect *effect)) {
    uint32_t *slot = (uint32_t *)((uint8_t *)guest_frame() + 8);

    if (CALL(Grave_GetCard, FIELD(uint8_t, effect, 2) & 1, KIND_POLYMERIZATION, slot) == 0 &&
        CALL(Grave_GetCard, FIELD(uint8_t, effect, 2) & 1, KIND_SUPER_POLYMERIZATION, slot) == 0)
        return 0;
    return CALL(Grave_ToHandBy, effect, FIELD(uint8_t, effect, 2) & 1, slot) & 0xffff0000u;
}

/* Thunder Dragon: one step of the state machine that plays out its effect, returns the next step */
typedef struct Cmd {
    uint16_t id;                    /* 0x00 */
    union {
        uint16_t flags;             /* 0x02  bit 0: the player, the rest goes into the number of the event posted */
        struct {
            uint8_t player;
            uint8_t unknown3;
        };
    };
    uint8_t attr;                   /* 0x04  bit 2: the effect does nothing */
} Cmd;
_Static_assert(offsetof(Cmd, id) == 0 &&
               offsetof(Cmd, flags) == 2 &&
               offsetof(Cmd, attr) == 4, "Cmd");

GAME_FN(0x585730, CDECLCALL, uint16_t, Run_ThunderDragon, (Cmd *cmd)) {
    if ((cmd->attr & 4) != 0)
        return 0;

    uint32_t state = Ask_RunStep;
    if (state - 0x64 > 0x1c)
        return 0;

    switch (state) {
    case 0x64: {
        uint16_t from = cmd->flags;
        uint32_t number = (uint32_t)(uint16_t)((from << 15) | EVENT_SHUFFLE_DECK);
        CALL(Event_Post, number, 0, 0, 0);
        return 0xa;
    }

    case 0x6f:
        CALL(Question_ViewOpponentsDeck, 1 - (cmd->player & 1));
        return 0x64;

    case 0x7d:
        return Dialog_Answer != 0 ? 0x7f : 0x64;

    case 0x7e: {
        uint32_t kind = CALL(Card_Kind, (uint32_t)cmd->id);
        int32_t count = (int32_t)CALL(Selection_Build, cmd->player & 1, kind, 0);
        if (count < 1)
            return 0x64;

        /* bits 1 and 2 of Duel_Seats say which players the computer plays */
        uint32_t seats = GAME_VAR(uint32_t, ADDR(Duel_Seats));
        uint32_t player = cmd->player & 1;
        if (((((seats >> 1) & 3) >> player) & 1) != 0) {
            Dialog_Answer = 1;
            return 0x7d;
        }

        uint32_t card = CALL(Card_FromKind, KIND_THUNDER_DRAGON);
        uint32_t name = CALL(Card_Name, card);
        uint8_t text[0x100];
        CALL(Format_ExpandString, text, 0x1c, name);
        CALL(Dialog_SetText, text);
        CALL(Dialog_SetKind, DIALOG_YES_NO, 0);
        return 0x7d;
    }

    case 0x7f: {
        uint32_t player = cmd->player & 1;
        uint32_t found = CALL(CardBank_FindAndPost, player, KIND_THUNDER_DRAGON);

        if (found != 0) {
            uint16_t from = cmd->flags;
            uint32_t hand_count = GAME_VAR(uint8_t, ADDR(Player_HandCount) + (from & 1) * 0xd44u);
            CALL(Event_Post, ((uint32_t)from << 15) | EVENT_SHOW_HAND_CARD, KIND_THUNDER_DRAGON, hand_count, 0);

            /* the state word: the high byte counts the cards left to show, the low byte flips over */
            uint8_t low = Ask_RunStep;
            uint16_t word = GAME_VAR(uint16_t, ADDR(Ask_RunStep));
            word = (uint16_t)((uint16_t)(uint8_t)(~low) ^ (uint16_t)((word & 0xff00u) - 1u));
            GAME_VAR(uint16_t, ADDR(Ask_RunStep)) = word;
            return (word & 0xff00u) != 0 ? 0x7e : 0x64;
        }
        return 0x6f;
    }

    case 0x80: {
        uint8_t current = Ask_RunStep;
        GAME_VAR(uint16_t, ADDR(Ask_RunStep)) = (uint16_t)((2u << 8) | current);
        return 0x7f;
    }

    default:
        return 0;
    }
}

/* Draws two cards */
GAME_FN(0x5859c0, CDECLCALL, uint32_t, Run_DrawTwo, (Effect *effect)) {
    return CALL(Player_Draw, effect->player, 2) & 0xffff0000u;
}

/* Lets the player send a card from their hand to the bottom of the deck */
GAME_FN(0x585b10, CDECLCALL, uint16_t, Run_YadoKaru, (Effect *effect)) {
    if (effect->negated)
        return 0;
    if (IS_COMPUTER(effect->player))
        return 0;

    switch (Ask_RunStep) {
    case 0x7e:
        if (Dialog_Answer == 0)
            return 0;
        if (Input_Pressed & INPUT_CANCEL)
            return 0x80;
        if (CALL(Pick_ClickedOn, PICK_HAND) == 0)
            return 0x7e;
        if (CALL(Pick_IsConfirmed) == 0)
            return 0x7e;
        CALL(Hand_ToDeck, effect->player, Cursor_Index, 0);
        return 0x80;
    case 0x80:
        if (PLAYER_OF(effect->player)->hand_count == 0)
            return 0;
        CALL(Dialog_SetText, STR(0x1e, "Do you wish to return a card from your hand to the bottom of your deck?"));
        CALL(Dialog_SetKind, DIALOG_YES_NO, 0);
        return 0x7e;
    }
    return 0;
}

/* the player not behind this effect draws two cards */
GAME_FN(0x585d30, CDECLCALL, uint32_t, Run_ChainsawInsect, (Effect *effect)) {
    uint32_t player = 1 - effect->player;
    return CALL(Player_Draw, player, 2) & 0xffff0000u;
}

/* Both players discard their hands and then draw five cards */
GAME_FN(0x5860e0, CDECLCALL, uint16_t, Run_MorphingJar, (Effect *effect)) {
    if (effect->negated)
        return 0;
    switch (CHAIN_STATE.run_step) {
    case 0x80:
        if (PLAYER_OF(effect->player)->hand_count != 0) {
            CALL(Hand_Discard, effect->player, 0, 0);
            return 0x80;
        }
        return 0x7f;
    case 0x7f:
        if (PLAYER_OF(1 - effect->player)->hand_count == 0)
            return 0x7e;
        CALL(Hand_Discard, 1 - effect->player, 0, 1);
        return 0x7f;
    case 0x7e:
        CALL(Trigger_Hold);
        CALL(Player_Draw, effect->player, 5);
        return 0x7d;
    case 0x7d:
        CALL(Player_Draw, 1 - effect->player, 5);
        CALL(Trigger_Release);
        return 0x7c;
    default:
        return 0;
    }
}

/* Unless it is negated, the other player draws three cards */
GAME_FN(0x586260, CDECLCALL, uint32_t, Run_HirosShadowScout, (Effect *effect)) {
    if (effect->negated)
        return (uint32_t)effect & 0xffff0000u;
    return CALL(Player_DrawCards, 1u - effect->player, 3, 1) & 0xffff0000u;
}

/* Graceful Charity: draw three cards, then discard; cards Parasite Paracide put into the hand can't be discarded */
GAME_FN(0x588260, CDECLCALL, uint32_t, Run_GracefulCharity, (Effect *effect))
{
    if (effect->negated)
        return (uint32_t)((uintptr_t)effect & 0xffff0000u);

    uint32_t player = effect->targets[0] & 1;
    Player *self = PLAYER_OF(player);

    uint16_t run = GAME_VAR(uint16_t, ADDR(Ask_RunStep));
    uint32_t step = run & 0xffu;
    uint32_t count = run >> 8;

    if (step == 0x7f) {
        int32_t hand_count = self->hand_count;
        int32_t remaining = hand_count - (int32_t)count;
        int32_t parasites = 0;

        if (hand_count > 0) {
            for (int32_t i = 0; i < (int32_t)self->hand_count; i++) {
                if (CALL(Hand_IsParasite, player, &self->hand[i]))
                    parasites++;
            }
        }

        remaining--;
        if (parasites > 1)
            remaining += 1 - parasites;

        if (remaining > 0)
            return (CALL(Question_Discard, player, remaining, 0, 0) & 0xffff0000u) | 0x7eu;
        return 0x7eu;
    }

    if (step == 0x80) {
        GAME_VAR(uint16_t, ADDR(Ask_RunStep)) = (uint16_t)((self->hand_count << 8) | 0x80u);
        return (CALL(Player_Draw, player, 3) & 0xffff0000u) | 0x7fu;
    }

    return (step - 0x80u) & 0xffff0000u;
}

/* the draw itself: the card's kind says how many, Pot of Greed two, Skelegel and Jar of Greed one */
GAME_FN(0x5887c0, CDECLCALL, uint32_t, Run_DrawCards, (Effect *effect)) {
    uint32_t player = effect->targets[0] & 1;
    if (effect->negated)
        return (uint32_t)effect & 0xffff0000;

    uint32_t count = 0;
    uint16_t kind = (uint16_t)CALL(Card_Kind, effect->id);
    if (kind == KIND_SKELENGEL || kind == KIND_JAR_OF_GREED)
        count = 1;
    else if (kind == KIND_POT_OF_GREED)
        count = 2;

    return CALL(Player_Draw, player, count) & 0xffff0000;
}

GAME_FN(0x5889a0, CDECLCALL, uint16_t, Run_InexperiencedSpy, (Effect *effect)) {
    if (effect->negated)
        return 0;
    if (((TARGET_PLAYER(effect->targets[0]) ^ effect->player) & 1) == 0)
        return 0;
    if (PLAYER_OF(1 - effect->player)->hand_count == 0)
        return 0;
    uint32_t step = Ask_RunStep;
    if (step == 0x7f) {
        if (CALL(Pick_ClickedOn, PICK_HAND << 16) == 0)
            return 0x7f;
        uint32_t r = CALL(Pick_IsConfirmed);
        if (r == 0)
            return 0x7f;
        uint32_t up = r & 0xFFFF0000;
        uint32_t event = up | ((uint32_t)effect->player << 15) | EVENT_LOOK_AT_CARD;
        uint32_t cursor_player = FIELD(uint16_t, &CURSOR.now.player, 0);
        uint32_t cursor_target = up | FIELD(uint8_t, &CURSOR.now.place, 0)
                                     | ((uint32_t)FIELD(uint8_t, &CURSOR.now.index, 0) << 8);
        CALL(Event_Post, event, cursor_player, cursor_target, 0);
        uint32_t a = CURSOR.now.player;
        uint32_t b = CURSOR.now.place;
        uint32_t c = CURSOR.now.index;
        r = CALL(Card_IdAt, a, b, c);
        CALL(Event_ShowFlip, 1 - effect->player, r);
        a = CURSOR.now.player;
        b = CURSOR.now.place;
        c = CURSOR.now.index;
        r = CALL(Card_IdAt, a, b, c);
        r = CALL(Card_Kind, r);
        CALL(Event_Post, EVENT_OF(1 - effect->player, EVENT_SHOW_HAND_CARD), r,
             (uint32_t)(uint16_t)c, 0);
        return 0;
    }
    if (step == 0x80) {
        CALL(Dialog_SetText, 0xf4);
        return 0x7f;
    }
    return 0;
}

/* Cheerful Coffin: its user may discard up to three Monster cards from their hand */
/* how far running the card has got: the step in the low byte, how many more discards are allowed above it */
#define ASK_STATE GAME_VAR(uint16_t, ADDR(Ask_RunStep))

GAME_FN(0x589030, CDECLCALL, uint16_t, Run_CheerfulCoffin, (Effect *effect, uint32_t target)) {
    uint32_t player = FIELD(uint8_t, effect, 6) & 1;    /* the player using it */
    if (effect->negated) return 0;
    switch (ASK_STATE & 0xff) {
    case 0x80:
        ASK_STATE = (ASK_STATE & 0xff) | 0x300;     /* up to three cards */
        if (!COMPUTER(player)) SHOW(0x29);
        return 0x7d;
    case 0x7f:
        if (ASK_STATE >> 8 == 0 || CALL(CanUse_CheerfulCoffin, effect, target, 0) == 0) return 0;
        if (COMPUTER(player)) {
            Dialog_Answer = 0;
            return 0x7e;
        }
        SHOW(0x28);
        YES_OR_NO(1, 0);
        return 0x7e;
    case 0x7e:
        return Dialog_Answer != 0 ? 0x7d : 0;
    case 0x7d: {
        CALL(Question_Discard, player, 1, 1, 0);
        uint32_t step = ASK_STATE;
        ASK_STATE = ((step & 0xff00) - 1) ^ (uint8_t)~step;     /* one card less to go */
        return 0x7f;
    }
    }
    return 0;
}

/* Upstart Goblin: its player draws a card, the other one gains 1000 life points */
GAME_FN(0x589920, CDECLCALL, uint16_t, Run_UpstartGoblin, (Effect *effect)) {
    if (effect->negated)
        return 0;
    if (Ask_RunStep != 0x80)
        return 0;

    CALL(Player_Draw, effect->player, 1u);
    CALL(Player_GainLife, 1u - effect->player, 1000u);
    return 0x7f;
}

/* Confiscation: a card of the other player's hand goes to the graveyard */
GAME_FN(0x589a90, CDECLCALL, uint32_t, Run_Confiscation, (Effect *effect)) {
    if (effect->negated)
        return (uint32_t)effect & 0xffff0000u;
    uint32_t player = effect->player;
    uint32_t step = Ask_RunStep;
    if (step == 0x7f) {
        uint32_t index = Question_Result;
        return CALL(Hand_Discard, 1u - player, index, 1) & 0xffff0000u;
    }
    if (step == 0x80) {
        uint32_t victim = effect->targets[0] & 1;
        if (victim == player)
            return CALL(Question_Discard, victim, 1, 0, 0) & 0xffff0000u;
        return (CALL(Question_OpponentsHandCard, player) & 0xffff0000u) | 0x7f;
    }
    return (uint32_t)effect & 0xffff0000u;
}

/* Delinquent Duo: the other player discards one card of their choice and one at random */
GAME_FN(0x589b10, CDECLCALL, uint32_t, Run_DelinquentDuo, (Effect *effect)) {
    if (effect->negated)
        return 0;
    uint32_t player = effect->targets[0] & 1;
    uint32_t step = Ask_RunStep;
    if (step == 0x7f)
        return (CALL(Question_Discard, player, 1, 0, 1) & 0xffff0000u) | 0x7e;
    if (step == 0x80)
        return (CALL(Question_DiscardRandom, player, 1, 1) & 0xffff0000u) | 0x7f;
    return 0;
}

/* Forceful Sentry: look at the other player's hand and shuffle one of its cards into their deck */
GAME_FN(0x589db0, CDECLCALL, uint16_t, Run_ForcefulSentry, (Effect *effect)) {
    uint8_t player = effect->targets[0] & 1;

    if (effect->negated) {
        return 0;
    }

    uint8_t step = Ask_RunStep;
    if (step == 0x7f) {
        uint16_t index = Question_Result;
        Card *card = (Card *)CALL(Card_At, player, PLACE_HAND, index);
        uint32_t word = card->word;

        CALL(Hand_ToDeck, player, index, 1);
        CALL(Event_Post, EVENT_OF(word >> 12 & 1, EVENT_SHUFFLE_DECK), 1, 0, 0);
        return 100;
    }

    if (step != 0x80) {
        return 0;
    }

    uint8_t asked = effect->player;
    if (player == asked) {
        CALL(Question_HandCard, asked, effect->id);
    } else {
        CALL(Question_OpponentsHandCard, asked);
    }
    return 0x7f;
}

/* Painful Choice: four cards from the top of the deck are shown and the other player picks one to go back on top */
GAME_FN(0x589eb0, CDECLCALL, uint16_t, Run_PainfulChoice, (Effect *effect, uint32_t cause)) {
    if (FIELD(uint8_t, effect, 4) & 4)      /* the effect is negated */
        return 0;

    switch (Ask_RunStep) {
    case 100:
        CALL(Event_Post, EVENT_SHUFFLE_DECK | (((uint32_t)effect->from << 15) & 0xffff), 1, 0, 0);
        return 99;

    case 122: {
        uint32_t player = FIELD(uint8_t, effect, 2) & 1;
        CALL(Deck_DiscardTop, player, 4, 0);
        return 100;
    }

    case 123: {
        uint32_t player = FIELD(uint8_t, effect, 2) & 1;
        uint32_t kind = CALL(Card_Kind, Question_Result);
        CALL(CardBank_FindAndPost, player, kind);
        kind = CALL(Card_Kind, Question_Result);
        CALL(Event_Post, (kind & 0xffff0000) | (((uint32_t)effect->from << 15) & 0xffff) | EVENT_SHOW_HAND_CARD,
             kind, GAME_VAR(uint8_t, ADDR(Player_HandCount) + player * 0xd44), 0);
        return 122;
    }

    case 124: {
        uint32_t player = FIELD(uint8_t, effect, 2) & 1;
        uint32_t computer = (GAME_VAR(uint32_t, ADDR(Duel_Seats)) >> 1) & 3;
        if (((computer >> player) & 1) == 0) {
            uint32_t name = CALL(Card_Name, Question_Result);
            char text[256];
            CALL(Format_ExpandString, text, 0x108, name);
            CALL(Dialog_SetText, text);
        }
        return 123;
    }

    case 125: {
        uint32_t player = FIELD(uint8_t, effect, 2) & 1;
        uint32_t deck = ADDR(Player_Deck) + player * 0xd44;
        uint16_t picked[6];
        for (int i = 0; i < 6; ++i)
            picked[i] = (uint16_t)(GAME_VAR(uint16_t, deck + i * 4) & 0xfff);
        CALL(Question_PickFromList, 1 - player, effect->id, picked, 5);
        return 124;
    }

    case 126: {
        uint32_t player = FIELD(uint8_t, effect, 2) & 1;
        CALL(Deck_PutPickedOnTop, player);
        return 125;
    }

    case 127: {
        uint32_t player = FIELD(uint8_t, effect, 2) & 1;
        uint32_t kind = (uint16_t)CALL(Card_Kind, effect->id);
        CALL(Selection_Open, player, 0xb, kind, 0);
        return 126;
    }

    case 128:
        if (CALL(CanUse_PainfulChoice, effect, cause, 0) != 0) {
            uint32_t player = FIELD(uint8_t, effect, 2) & 1;
            uint32_t computer = (GAME_VAR(uint32_t, ADDR(Duel_Seats)) >> 1) & 3;
            if (((computer >> player) & 1) == 0)
                CALL(Dialog_SetText, 0x2b);
            return 127;
        }
        return 0;

    default:
        return 0;
    }
}

/* Graverobber: move the targeted card from the graveyard to the other player's hand, and mark it as played */
GAME_FN(0x58a170, CDECLCALL, uint16_t, Run_Graverobber, (Effect *effect)) {
    if (!effect->negated && effect->target_count == 2) {
        Card card;
        card.word = (uint32_t)effect->targets[0] | (uint32_t)effect->targets[1] << 16;

        if (CALL(Grave_ToOpponentsHand, effect, 1 - effect->player, &card) != 0) {
            uint32_t mark = Card_Serial(card.word) << 8 | LINK_MARK;
            CALL(Player_AddMark, effect->player, effect->id, mark);
        }
    }
    return 0;
}

/* Numinous Healer and Attack and Receive */
GAME_FN(0x58b810, CDECLCALL, uint16_t, Run_CountCopiesInGrave, (Effect *effect))
{
    if (effect->negated) return 0;

    switch (KIND(effect->id)) {
    case KIND_NUMINOUS_HEALER:
        CALL(Player_GainLife, effect->player, 1000);
        for (int copy = 0; copy < (int)CALL(Grave_CountKind, effect->player, CALL(Card_Kind, effect->id)); copy++)
            CALL(Player_GainLife, effect->player, 500);
        break;
    case KIND_ATTACK_AND_RECEIVE:
        CALL(Player_TakeDamage, 1 - effect->player, 700);
        for (int copy = 0; copy < (int)CALL(Grave_CountKind, effect->player, CALL(Card_Kind, effect->id)); copy++)
            CALL(Player_TakeDamage, 1 - effect->player, 300);
        break;
    }
    return 0;
}

/* Appropriate: draw two cards */
GAME_FN(0x58b930, CDECLCALL, uint32_t, Run_Appropriate, (Effect *effect))
{
    if (effect->negated) return 0;

    Place *place = PLACE_OF(effect->player, effect->place);
    uint32_t result = 0;

    if (place->card.id == effect->id && effect->part == 1)
        result = CALL(Player_Draw, effect->player, 2);

    return result & 0xffff0000u;
}

GAME_FN(0x58b9a0, CDECLCALL, uint16_t, Run_ForcedRequisition, (Effect *effect))
{
    if (effect->negated) return 0;
    if (PLACE_OF(effect->player, effect->place)->card.id != effect->id) return 0;
    if (effect->part != 1) return 0;

    switch (Ask_RunStep) {
    case 0x7f: {
        uint32_t other = 1 - effect->player;
        uint32_t count = PLACE_OF(effect->player, effect->place)->value + 1;
        uint32_t hand_count = PLAYER_OF(other)->hand_count;
        if (count >= hand_count) count = hand_count;
        uint32_t result = CALL(Question_Discard, other, count, 0, 1);
        return result & 0xffff0000u;
    }
    case 0x80: {
        uint32_t result = CALL(Place_ChangeFlag, effect->player, effect->place, PLACE_FLAG_REQUISITIONED, 0);
        return (result & 0xffff0000u) | 0x7f;
    }
    default:
        return 0;
    }
}

GAME_FN(0x58ba80, CDECLCALL, uint16_t, Run_BackupSoldier, (Effect *effect)) {
    uint16_t flags = effect->flags;
    if (flags & 4)
        return 0;
    if ((flags & 0xe000) == 0)
        return 0;
    if (Ask_RunStep != 0x80)
        return 0;

    uint32_t index = flags >> 13;
    uint16_t serial = effect->targets[index - 1];
    int32_t card_index = (int32_t)CALL(Grave_FindCopy, FIELD(uint8_t, effect, 2) & 1, serial);
    if (card_index >= 0) {
        uint32_t card = CALL(Card_At, FIELD(uint8_t, effect, 2) & 1, PLACE_GRAVE, card_index);
        CALL(Grave_ToHandBy, effect, FIELD(uint8_t, effect, 2) & 1, card);
    }

    uint16_t current = effect->flags;
    effect->flags = (uint16_t)(((current & 0xe000) - 1) ^ (~current & 0x1fff));
    return 0x80;
}

/* The lasting effect of Inspection: shows a random card of the other player's hand */
GAME_FN(0x58c2e0, CDECLCALL, uint32_t, Run_Inspection, (Effect *effect)) {
    if (effect->negated)
        return 0;

    uint32_t from = effect->from;
    uint32_t player = from & 1;
    if (GAME_VAR(Card, ADDR(Place_Card) + (from >> 1 & 0x1f) * 0x90 + player * 0xd44).id != effect->id)
        return 0;
    if ((from & 0x3000) != 0x1000)
        return 0;

    uint32_t other = 1 - player;
    uint32_t count = GAME_VAR(uint16_t, ADDR(Player_HandCount) + other * 0xd44) & 0xff;
    if (count == 0)
        return 0;

    uint32_t index = CALL(Rand_Range, count);
    uint32_t card = CALL(Card_IdAt, other, PLACE_HAND, index) & 0xffff;

    uint32_t posted = CALL(Event_Post, EVENT_OF(other, EVENT_SHOW_RANDOM_PICK), 0, 0, 0);
    CALL(Event_Post, ((posted & 0xffff0000u) | from) << 15 | EVENT_LOOK_AT_CARD, other, (index & 0xff) << 8 | PLACE_HAND, 0);
    CALL(Event_ShowFlip, other, card);
    uint32_t kind = CALL(Card_Kind, card, index, 0);

    return CALL(Event_Post, EVENT_OF(other, EVENT_SHOW_HAND_CARD), kind, index, 0) & 0xffff0000u;
}

/* Carries one step of the hand exchange questions on and moves to the next card's step. */
GAME_FN(0x58cb70, CDECLCALL, uint32_t, Run_Exchange, (Effect *effect)) {
    if (effect->negated)
        return (uint32_t)effect & 0xffff0000u;

    switch (Ask_RunStep) {
    case KIND_ANSATSU: {
        uint16_t picked = Question_Result;
        effect->targets[1] = picked;
        uint32_t r = CALL(Event_Post, EVENT_OF(effect->player, EVENT_SWAP_HAND_CARDS), picked, effect->targets[0], 0);
        return (r & 0xffff0000u) | 0x64;
    }
    case KIND_KING_OF_THE_BEASTS: {
        uint16_t picked = Question_Result;
        effect->targets[0] = picked;
        uint32_t r = CALL(Question_OpponentsHandCard, 1 - effect->player);
        return (r & 0xffff0000u) | KIND_ANSATSU;
    }
    case KIND_ASSAULT_MERCENARY: {
        uint32_t r = CALL(Question_OpponentsHandCard, effect->player);
        return (r & 0xffff0000u) | KIND_KING_OF_THE_BEASTS;
    }
    }

    return (uint32_t)effect & 0xffff0000u;
}

/* Card Destruction: each player discards their hand and draws just as many cards */
GAME_FN(0x58e1f0, CDECLCALL, uint16_t, Run_CardDestruction, (Effect *effect)) {
    if (effect->negated) {
        return 0;
    }

    switch (CHAIN_STATE.run_step) {
    case 0x7e: {
        uint32_t turn = Duel_Phase & 1;
        CALL(Player_Draw, 1 - turn, effect->targets[1 - turn]);
        CALL(Trigger_Release);
        return 0x7d;
    }
    case 0x7f: {
        CALL(Trigger_Hold);
        uint32_t turn = Duel_Phase & 1;
        CALL(Player_Draw, turn, effect->targets[turn]);
        return 0x7e;
    }
    case 0x80:
        for (uint32_t pass = 0; pass < 2; pass++) {
            uint32_t player = (Duel_Phase & 1) ^ pass;
            volatile uint8_t *hand_count = &PLAYERS[player].hand_count;
            effect->targets[player] = *hand_count;
            uint32_t count = *hand_count;
            for (int32_t card = count - 1; card >= 0; card--)
                CALL(Hand_Discard, player, card, (FIELD(uint8_t, effect, 2) & 1) != player);
        }
        return 0x7f;
    }

    return 0;
}

/* Rigras Leever: asks both players to discard a card, the controller's opponent first */
GAME_FN(0x58ea30, CDECLCALL, uint16_t, Run_RigrasLeever, (Effect *effect)) {
    if (effect->negated)
        return 0;

    uint32_t player = effect->player;

    switch (Ask_RunStep) {
    case 0x7f:
        if (PLAYER_OF(1 - player)->hand_count != 0)
            CALL(Question_Discard, 1 - player, 1, 0, 1);
        return 0x7e;
    case 0x80:
        if (PLAYER_OF(player)->hand_count != 0)
            CALL(Question_Discard, player, 1, 0, 0);
        return 0x7f;
    }
    return 0;
}

/* Card of Safe Return: as long as its card is still where the lasting effect lies, its owner draws one */
GAME_FN(0x590010, CDECLCALL, uint16_t, Run_CardOfSafeReturn, (Effect *effect)) {
    uint32_t player = effect->from & 1;
    uint32_t place = effect->from >> 1 & 0x1f;
    if (!effect->negated && effect->part == 1 && PLACE_OF(player, place)->card.id == effect->id)
        CALL(Player_Draw, player, 1);
    return 0;
}

/* Monster Reincarnation: before the end phase it only places its mark on the monster, in the end
 * phase it has the marked monster picked and returns it to the hand */
GAME_FN(0x590080, CDECLCALL, uint16_t, Run_MonsterReincarnation, (Effect *effect)) {
    /* the phase sits in bits 1 to 3 of the byte, 0x0a is the end phase */
    if ((Duel_Phase & 0x0e) != 0x0a) {
        /* bit 2 of the flags byte: the effect is negated */
        if (FIELD(uint8_t, effect, 4) & 4)
            return 0;
        CALL(Player_AddMark, effect->player, effect->id, LINK_MARK);
        return 0;
    }

    switch (Ask_RunStep) {
    case 0x7e: {
        uint32_t card = CALL(Table_GetEntry);
        CALL(Grave_ToHandBy, effect, effect->player, card);
        return 0x78;
    }
    case 0x7f: {
        uint32_t kind = CALL(Card_Kind, effect->id) & 0xffff;
        CALL(Selection_Open, effect->player, 6, kind, 0);
        return 0x7e;
    }
    case 0x80: {
        uint32_t kind = CALL(Card_Kind, effect->id);
        uint32_t count = CALL(Selection_Build, effect->player, kind, 0);
        if (count == 0)
            return 0;
        /* bit 1 + player of the byte: bit n says the computer plays player n */
        if ((((uint32_t)Duel_Seats) >> 1 >> effect->player) & 1) {
            CALL(Cpu_PickCard, effect->player, effect->id, 0);
            return 0x7e;
        }
        CALL(Dialog_SetText, STR(0x4d, "Select a @2Monster@0 to be returned to your @2hand@0."));
        return 0x7f;
    }
    }
    return 0;
}

/* Lady Panther, Crimson Sentry, Emperor Sem and The Forgiving Maiden: return a card from the
 * graveyard to the deck or hand, and leave the mark that counts the effect as answered */
GAME_FN(0x5901a0, CDECLCALL, uint16_t, Run_TakeBackFromGrave, (Effect *effect)) {
    uint16_t from = effect->from;
    if ((from & 0x3000) != 0x2000) {
        uint32_t card_id = effect->id;
        uint32_t player = (((uint32_t)from >> 14) & 1) ^ (from & 1);
        CALL(Player_AddMark, player, card_id, 3);
        uint32_t computer = ((uint32_t)Duel_Seats >> 1) & 3;
        uint16_t seat = (uint16_t)computer;
        seat = (uint16_t)((uint32_t)seat >> (player & 31));
        if (((uint8_t)~seat & 1) != 0) {
            CALL(Dialog_SetText, 0x9c);
        }
        return 0;
    }

    uint8_t step = Ask_RunStep;
    if (step == 0x7e) {
        uint32_t kind = CALL(Card_Kind, effect->id) & 0xffff;
        uint32_t diff = kind - KIND_LADY_PANTHER;
        if (diff > 0xe) return 0;
        switch (kind) {
        case KIND_LADY_PANTHER: {
            uint32_t word1 = ((Card *)CALL(Table_GetEntry))->word;
            uint32_t word2 = ((Card *)CALL(Table_GetEntry))->word;
            uint32_t serial = ((word2 >> 12) & 1) + ((word1 >> 24) & 0x7f) * 2;
            uint32_t player = effect->from & 1;
            CALL(Grave_ToDeck, player, serial, 1);
            return 0;
        }
        case KIND_CRIMSON_SENTRY:
        case KIND_EMPEROR_SEM: {
            uint32_t word1 = ((Card *)CALL(Table_GetEntry))->word;
            uint32_t word2 = ((Card *)CALL(Table_GetEntry))->word;
            uint32_t serial = ((word2 >> 12) & 1) + ((word1 >> 24) & 0x7f) * 2;
            uint32_t player = effect->from & 1;
            CALL(Grave_ToDeck, player, serial, 0);
            return 0;
        }
        case KIND_THE_FORGIVING_MAIDEN: {
            uint32_t card = CALL(Table_GetEntry);
            uint32_t player = effect->from & 1;
            CALL(Grave_ToHandBy, effect, player, card);
            return 0;
        }
        default:
            return 0;
        }
    }
    if (step == 0x7f) {
        uint32_t kind = CALL(Card_Kind, effect->id) & 0xffff;
        uint32_t player = effect->from & 1;
        CALL(Selection_Open, player, 6, kind, 0);
        return 0x7e;
    }
    if (step == 0x80) {
        uint32_t kind = CALL(Card_Kind, effect->id);
        uint32_t player = effect->from & 1;
        uint32_t built = CALL(Selection_Build, player, kind, 0);
        if (built == 0) return 0;
        uint16_t from = effect->from;   /* read again, the selection may have changed it */
        uint32_t computer = ((uint32_t)Duel_Seats >> 1) & 3;
        uint16_t seat = (uint16_t)computer;
        seat = (uint16_t)((uint32_t)seat >> (from & 1));
        if ((seat & 1) != 0) {
            uint32_t picker = from & 1;
            CALL(Cpu_PickCard, picker, effect->id, 0);
            return 0x7e;
        }
        uint32_t picked_kind = CALL(Card_Kind, effect->id) & 0xffff;
        uint32_t diff = picked_kind - KIND_LADY_PANTHER;
        if (diff > 0xe) return 0x7f;
        switch (picked_kind) {
        case KIND_LADY_PANTHER:
        case KIND_CRIMSON_SENTRY:
            CALL(Dialog_SetText, 0x4c);
            return 0x7f;
        case KIND_EMPEROR_SEM:
            CALL(Dialog_SetText, 0x4e);
            return 0x7f;
        case KIND_THE_FORGIVING_MAIDEN:
            CALL(Dialog_SetText, 0x4d);
            return 0x7f;
        default:
            return 0x7f;
        }
    }
    return 0;
}

/* Wroughtweiler's effect: picks a monster and moves it from the graveyard to the hand. */
GAME_FN(0x590a20, CDECLCALL, uint16_t, Run_Wroughtweiler, (Effect *effect)) {
    if (effect->negated) return 0;

    uint32_t state = Ask_RunStep;
    uint32_t player = effect->player;

    switch (state) {
    case 0x7c:
    case 0x7d:
        if (!IS_COMPUTER(player)) {
            CALL(Selection_FindIndexByNumber, (state == 0x7c) + 1);
        } else {
            CALL(Cpu_PickCard, player, effect->id, 0);
        }
        uint32_t entry = CALL(Table_GetEntry);
        CALL(Grave_ToHandBy, effect, effect->player, entry);
        return Ask_RunStep - 1;
    case 0x7e: {
        uint32_t kind = CALL(Card_Kind, effect->id);
        CALL(Selection_Open, player, 8, kind & 0xffff, 0);
        return 0x7d;
    }
    case 0x7f:
        if (!IS_COMPUTER(player)) {
            CALL(Dialog_SetText, 0x58);
            return 0x7e;
        }
        return 0x7d;
    case 0x80: {
        int32_t count = (int32_t)CALL(Selection_Build, player, KIND_WROUGHTWEILER, 0);
        return count > 1 ? 0x7f : 0;
    }
    default:
        return 0;
    }
}
