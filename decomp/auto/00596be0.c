#include "../decomp.h"

typedef struct Card596be0 {
    uint16_t w00; /* 0x00 */
    uint8_t  b02; /* 0x02 */
    uint8_t  b03; /* 0x03 */
    uint16_t w04; /* 0x04 */
} Card596be0;
_Static_assert(offsetof(Card596be0, b02) == 2 && offsetof(Card596be0, w04) == 4, "Card596be0");

static uint32_t Card596be0_Finish(Card596be0 *card, uint32_t uVar2, uint32_t iVar4)
{
    uint32_t offset = iVar4 * 0x90u + (uVar2 & 1u) * 0xd44u;
    uint16_t *base = &GAME_VAR(uint16_t, Place_Card);
    uint16_t raw = *(uint16_t *)((uint8_t *)base + offset);
    uint32_t value = ((uint32_t)raw) & 0xfffu;
    uint32_t result = CALL(Card_Level, value);
    result = result + 1u;
    CALL(sub_592a50, card, result);
    return 1;
}

/* handles card state 0/1 selection and flag processing */
GAME_FN(0x596be0, CDECLCALL, uint32_t, Card_ProcessState, (Card596be0 *card)) {
    uint8_t state = GAME_VAR(uint8_t, Ask_TargetStep);

    if (state == 0) {
        uint32_t bits;
        uint32_t shift;
        uint32_t outer;

        card->w04 &= 0x1fff;

        bits = ((uint32_t)GAME_VAR(uint8_t, Duel_Seats) >> 1) & 3u;
        shift = (uint32_t)(card->b02 & 1u);

        if (((bits >> shift) & 1u) != 0) {
            for (outer = 0; outer < 2u; ++outer) {
                uint32_t u = ((uint32_t)(card->b02 & 1u)) ^ ((outer == 0u) ? 1u : 0u);
                uint32_t inner;

                for (inner = 0; inner < 5u; ++inner) {
                    if (CALL(Effect_IsTarget, card, u, inner) != 0) {
                        CALL(Place_Tribute, u, inner);
                        return Card596be0_Finish(card, u, inner);
                    }
                }
            }
            return 1;
        }

        CALL(Dialog_SetText, 0x9au);

        {
            uint8_t al = GAME_VAR(uint8_t, Ask_TargetStep);
            uint8_t dl = (uint8_t)(al + 1u);
            dl = (uint8_t)(dl ^ al);
            GAME_VAR(uint16_t, Ask_TargetStep) ^= (uint16_t)dl;
        }
        return 0;
    }

    if (state == 1) {
        if ((GAME_VAR(uint32_t, Input_Pressed) & 0x102u) != 0) {
            uint8_t dl = (uint8_t)(state - 1u);
            dl = (uint8_t)(dl ^ state);
            GAME_VAR(uint16_t, Ask_TargetStep) ^= (uint16_t)dl;
            return 0;
        }

        CALL(Hint_WrongTarget);

        if (CALL(Pick_ClickedOn, 0x00f000f0u) == 0) {
            return 0;
        }

        {
            uint32_t eax = GAME_VAR(uint32_t, Cursor_Place);
            uint32_t ecx = GAME_VAR(uint32_t, Cursor_Index);
            uint32_t esi = GAME_VAR(uint32_t, Cursor_Player);
            uint32_t edi = eax + ecx;

            if (CALL(Effect_IsTarget, card, esi, edi) == 0) {
                return 0;
            }
            if (CALL(Pick_IsConfirmed) == 0) {
                return 0;
            }

            CALL(Place_Tribute, esi, edi);
            return Card596be0_Finish(card, esi, edi);
        }
    }

    return 0;
}
