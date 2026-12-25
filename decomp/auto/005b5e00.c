#include "../types/duel.h"

typedef struct PlayRequest {
    uint16_t kind;
    uint16_t unknown2;
    uint32_t wants;         /* called with the effect the card would have */
} PlayRequest;

/* the card the computer decided to use goes into the menu. The menu's words are written whole, so that the byte
 * next to each value stays */
static void PickCard(uint32_t card, const Card *source) {
    Menu_Cursor &= 0xff;
    Menu_Card = (uint16_t)card;
    Menu_Serial ^= (uint16_t)((Card_Serial(source->word) ^ GAME_VAR(uint8_t, ADDR(Menu_Serial))) & 0xff);
}

static void PickIndex(uint32_t index) {
    Menu_Index ^= (uint16_t)((index ^ GAME_VAR(uint8_t, ADDR(Menu_Index))) & 0xff);
}

/* Menu_Place's high byte: the player and the place */
static void PickSpot(uint32_t spot) {
    Menu_Place = (uint16_t)((spot << 8) | GAME_VAR(uint8_t, ADDR(Menu_Place)));
}

static void PickAction(void) {
    Menu_State = (uint16_t)((GAME_VAR(uint32_t, ADDR(Menu_State)) & 0xff9f) | 0x1e);
}

/* a card on the table: the row is the place, the position in it the index */
static void PickOnTable(uint32_t card, uint32_t player, int32_t place, const Card *source) {
    PickCard(card, source);
    Menu_Place = (uint16_t)((((player & 1) << 8) | GAME_VAR(uint8_t, ADDR(Menu_Place))) ^ (uint32_t)(place / 5 * 5) << 9);
    PickIndex(place % 5);
    PickAction();
}

/* uses the card the request asks for, from the table if it lies there, otherwise from the hand */
GAME_FN(0x5b5e00, CDECLCALL, uint32_t, Cpu_TryPlay, (uint32_t player, PlayRequest *request)) {
    uint16_t words[10];
    Effect *effect = (Effect *)words;
    uint32_t card, seat, place, word;
    Place *spot;
    int32_t index;
    int k;

    card = CALL(Card_FromKind, request->kind) & 0xffff;
    if (CALL(Card_IsNegated, player, PLACE_SPELL, card))
        return 0;

    seat = (player & 1) * sizeof(Player);

    if (CALL(Card_IsMonster, card)) {
        for (place = 0; (int32_t)place <= 4; place++) {
            spot = (Place *)(ADDR(Place_Card) + seat + place * sizeof(Place));
            word = spot->card.word;
            if ((word & 0xfff) == card && spot->face_up) {
                for (k = 0; k < 10; k++) words[k] = 0;
                effect->id = card;
                effect->player = player;
                effect->place = place;
                effect->part = 1;
                effect->serial = Card_Serial(word);
                if (CALL(Effect_CanUseFaceUp, words, 0) != 0 &&
                    CALL_CDECL(request->wants, words, 0) != 0) {
                    PickOnTable(card, player, place, &spot->card);
                    return 1;
                }
            }
        }
        return 0;
    }

    for (place = 5; (int32_t)place <= 10; place++) {
        spot = (Place *)(ADDR(Place_Card) + seat + place * sizeof(Place));
        word = spot->card.word;
        if ((word & 0xfff) == card) {
            for (k = 0; k < 10; k++) words[k] = 0;
            effect->id = card;
            effect->player = player;
            effect->place = place;
            effect->serial = Card_Serial(word);
            if (CALL(Effect_CanUseAt, words, player, player, place) != 0 &&
                CALL_CDECL(request->wants, words, 0) != 0) {
                PickOnTable(card, player, place, &spot->card);
                return 1;
            }
        }
    }

    index = (int32_t)CALL(Hand_FindKind, player, request->kind);
    if (index < 0)
        return 0;

    {
        uint32_t side = player & 1;
        Card *in_hand = (Card *)(ADDR(Player_Hand) + (side * 0x351 + (uint32_t)index) * 4);
        for (k = 0; k < 10; k++) words[k] = 0;
        effect->id = card;
        effect->player = side;
        effect->place = PLACE_HAND;
        effect->serial = Card_Serial(in_hand->word);
        if (CALL(Effect_CanUseInHand, words, player, (uint32_t)index) == 0)
            return 0;
        if (CALL_CDECL(request->wants, words, 0) == 0)
            return 0;

        PickCard(card, in_hand);
        PickIndex(index);
        PickSpot(side | PLACE_HAND << 1);
        PickAction();
        return 1;
    }
}
