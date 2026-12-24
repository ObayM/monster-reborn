#include "../decomp.h"

/* checks whether a card can be used for the selection matching its flag */
typedef struct CardCheckInput_580710 {
    uint16_t id;    /* 0x00 */
    uint8_t flag;   /* 0x02 */
} CardCheckInput_580710;
_Static_assert(offsetof(CardCheckInput_580710, id) == 0 && offsetof(CardCheckInput_580710, flag) == 2, "CardCheckInput_580710");

GAME_FN(0x580710, CDECLCALL, uint32_t, sub_580710, (CardCheckInput_580710 *input)) {
    uint32_t mode = input->flag & 1;
    uint32_t cardId;
    int32_t result;

    if (CALL_CDECL(0x56a000, mode) == 0) {
        return 0;
    }
    if (CALL_CDECL(0x570b40, mode) == 0) {
        return 0;
    }
    if ((int32_t)CALL_CDECL(0x5699c0, 0x402) > 0) {
        return 0;
    }

    cardId = CALL_CDECL(0x4022e0, (uint32_t)input->id);
    result = (int32_t)CALL_CDECL(0x599e30, mode, cardId, 0);
    return result > 0 ? 1u : 0u;
}
