#include "../types/duel.h"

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
