#include "../decomp.h"

/* checks a card/player condition and posts event 0xb1 or 0x15..0x18 accordingly */
typedef struct {
    uint16_t word0; /* 0x00 */
    uint16_t word1; /* 0x02 */
    uint8_t flags;  /* 0x04 */
} CardCheckArg_58b5e0;
_Static_assert(offsetof(CardCheckArg_58b5e0, word0) == 0 &&
               offsetof(CardCheckArg_58b5e0, word1) == 2 &&
               offsetof(CardCheckArg_58b5e0, flags) == 4, "CardCheckArg_58b5e0");

GAME_FN(0x58b5e0, CDECLCALL, uint16_t, sub_58b5e0, (CardCheckArg_58b5e0 *param)) {
    if (param->flags & 4) return 0;

    uint8_t mode = GAME_VAR(uint8_t, 0xa55c8a);

    if (mode == 0x7f) {
        uint32_t id = CALL_CDECL(0x4022e0, (uint32_t)param->word0) & 0xffff;
        uint32_t t = id - 0x470;
        if (t <= 3) {
            uint32_t ev;
            if (t == 0) ev = 0x15;
            else if (t == 1) ev = 0x16;
            else if (t == 2) ev = 0x18;
            else ev = 0x17;
            uint32_t p1 = (((uint32_t)(param->word1 & 1)) << 15) | ev;
            CALL_CDECL(0x5b9170, p1, 1u, 0u, 0u);
        }
        return 0;
    }

    if (mode != 0x80) return 0;

    uint8_t *base0 = &GAME_VAR(uint8_t, 0xa5604a);
    for (uint32_t i = 0; i < 2; i++) {
        uint32_t player;
        if (i == 0) player = 1u - (uint32_t)(param->word1 & 1);
        else player = (uint32_t)(param->word1 & 1);

        uint32_t a = player & 1;
        uint8_t *block = base0 + a * 0xd44;

        for (uint32_t slot = 5; slot <= 10; slot++) {
            uint8_t *p = block + (slot - 5) * 0x90;
            uint32_t cardId = (*(uint32_t *)(p - 6)) & 0xfff;
            if (cardId == 0) continue;
            if ((p[0] & 2) == 0) continue;

            uint32_t id = CALL_CDECL(0x4022e0, (uint32_t)param->word0) & 0xffff;
            uint32_t t = id - 0x470;
            if (t > 3) continue;

            int match = 0;
            if (t == 0) {
                if ((uint16_t)CALL_CDECL(0x402700, cardId) == 3) {
                    match = 1;
                } else if ((uint16_t)CALL_CDECL(0x4025d0, cardId) < 0x15) {
                    match = 1;
                }
            } else if (t == 1) {
                if ((uint16_t)CALL_CDECL(0x402700, cardId) == 2 &&
                    (uint16_t)CALL_CDECL(0x4025d0, cardId) == 0x16)
                    match = 1;
            } else if (t == 2) {
                if ((uint16_t)CALL_CDECL(0x402700, cardId) == 4 &&
                    (uint16_t)CALL_CDECL(0x4025d0, cardId) == 0x16)
                    match = 1;
            } else {
                if ((uint16_t)CALL_CDECL(0x402700, cardId) == 4 &&
                    (uint16_t)CALL_CDECL(0x4025d0, cardId) == 0x15)
                    match = 1;
            }
            if (match) {
                uint32_t p1 = (player != 0) ? 0x8000u : 0u;
                p1 |= 0xb1u;
                CALL_CDECL(0x5b9170, p1, slot, 1u, 0u);
            }
        }
    }
    return 0x7f;
}
