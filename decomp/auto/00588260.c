#include "../cards.h"

/* Graceful Charity: draw three cards, then discard; cards Parasite Paracide put into the hand can't be discarded */
GAME_FN(0x588260, CDECLCALL, uint32_t, Run_GracefulCharity, (Effect *effect))
{
    uint32_t player = FIELD(uint8_t, effect, 6) & 1u;
    uint16_t run;
    uint32_t step, count;
    uint8_t *hand_counts;
    uint32_t *hands;

    if (effect->negated)
        return (uint32_t)(uintptr_t)effect & 0xffff0000u;

    run = GAME_VAR(uint16_t, ADDR(Ask_RunStep));
    step = (uint32_t)(run & 0xffu);
    count = (uint32_t)(run >> 8);

    hand_counts = &Player_HandCount;
    hands = &Player_Hand;

    if (step == 0x7fu) {
        uint32_t player_offset = player * 0xd44u;
        int32_t hand_count = (int32_t)hand_counts[player_offset];
        int32_t remaining = hand_count - (int32_t)count;
        int32_t parasites = 0;

        if (hand_count > 0) {
            uint32_t *card = hands + player * 0x351u;
            int32_t i = 0;

            do {
                if (CALL(Hand_IsParasite, player, (uint32_t)card) != 0)
                    parasites++;
                card++;
                i++;
            } while (i < (int32_t)hand_counts[player_offset]);
        }

        remaining--;
        if (parasites > 1)
            remaining += 1 - parasites;

        if (remaining > 0)
            return (CALL(Question_Discard, player, (uint32_t)remaining, 0u, 0u) & 0xffff0000u) | 0x7eu;
        return 0x7eu;
    }

    if (step == 0x80u) {
        uint32_t hand_count = (uint32_t)hand_counts[player * 0xd44u];

        GAME_VAR(uint16_t, ADDR(Ask_RunStep)) = (uint16_t)((hand_count << 8) | 0x80u);
        return (CALL(Player_Draw, player, 3u) & 0xffff0000u) | 0x7fu;
    }

    return (step - 0x80u) & 0xffff0000u;
}
