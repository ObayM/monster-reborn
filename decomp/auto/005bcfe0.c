#include "../types/duel.h"

/* asks which card to pick: the first entry comes from the caller, then count cards from the list */
GAME_FN(0x5bcfe0, CDECLCALL, uint32_t, Question_PickFromList,
        (uint32_t player, uint32_t first, uint32_t choices, int32_t count))
{
    uint16_t list[8];

    list[0] = (uint16_t)first;
    if (count > 0) {
        const uint8_t *source = (const uint8_t *)(uintptr_t)choices;
        for (int32_t i = 0; i < count; ++i) {
            list[i + 1] = (uint16_t)(source[i * 2] | (uint16_t)source[i * 2 + 1] << 8);
        }
    }
    return CALL(Question_AskWith, player, QUESTION_PICK_FROM_LIST, list, (uint32_t)count + 1u);
}
