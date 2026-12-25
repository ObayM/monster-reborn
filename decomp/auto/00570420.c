#include "../types/duel.h"

GAME_FN(0x570420, CDECLCALL, uint32_t, Card_IsFaceUp, (uint32_t player, uint32_t place, int32_t idx)) {
    switch (place) {
    case PLACE_HAND:
        if (player != (Duel_Seats & 1) && !CALL(Player_HandIsOpen, player))
            return 0;
        return 1;
    case PLACE_FUSION:
        return 0;
    case PLACE_DECK:
        return CALL(Hand_IsParasite, player, ADDR(Player_Deck) + ((uint32_t)idx + (player & 1) * 849) * 4);
    case PLACE_GRAVE:
        return 1;
    case PLACE_BANISHED: {
        uint32_t slot = (uint32_t)idx + (player & 1) * 849 * 2;
        uint8_t how = *(volatile uint8_t *)(ADDR(Player_BanishedHow) + slot * 2);
        if (how == 0x40)
            return (*(volatile uint8_t *)(ADDR(Player_BanishedHowHigh) + slot * 2) >> 1) & 1;
        if (how == 0x80)
            return 0;
        return 1;
    }
    }

    int32_t spot = (int32_t)(place + (uint32_t)idx);
    if (spot > PLACE_FIELD) {
        uint32_t state = Battle_State & 0xffff;
        uint32_t copy = (player == (state & 1) && place == ((state >> 8) & 7))
            ? ADDR(Battle_AttackerCard) : ADDR(Battle_TargetCard);
        return (*(volatile uint8_t *)(copy + 6) >> 1) & 1;
    }
    return (*(volatile uint8_t *)(ADDR(Place_Flags) + (uint32_t)spot * 144 + (player & 1) * 849 * 4) >> 1) & 1;
}
