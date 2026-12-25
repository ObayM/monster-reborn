#include "../decomp.h"

/* checks whether a card can be used for the selection matching its flag */
typedef struct CardCheckInput_580710 {
    uint16_t id;    /* 0x00 */
    uint8_t flag;   /* 0x02 */
} CardCheckInput_580710;
_Static_assert(offsetof(CardCheckInput_580710, id) == 0 && offsetof(CardCheckInput_580710, flag) == 2, "CardCheckInput_580710");

GAME_FN(0x580710, CDECLCALL, uint32_t, CanUse_MonsterReborn, (CardCheckInput_580710 *input)) {
    uint32_t mode = input->flag & 1;
    uint32_t cardId;
    int32_t result;

    if (CALL(Field_CountFreeZones, mode) == 0) {
        return 0;
    }
    if (CALL(Player_CanSpecialSummon, mode) == 0) {
        return 0;
    }
    if ((int32_t)CALL(Field_CountActiveBoth, 0x402) > 0) {
        return 0;
    }

    cardId = CALL(Card_Kind, (uint32_t)input->id);
    result = (int32_t)CALL(Selection_Build, mode, cardId, 0);
    return result > 0 ? 1u : 0u;
}
