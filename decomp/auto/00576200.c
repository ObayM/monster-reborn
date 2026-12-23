#include "../decomp.h"

typedef struct CardRef {
    uint16_t id;      /* 0x00 */
    uint16_t flags;   /* 0x02 */
    uint8_t  flags4;  /* 0x04 */
} CardRef;
_Static_assert(offsetof(CardRef, id) == 0 && offsetof(CardRef, flags) == 2 && offsetof(CardRef, flags4) == 4, "CardRef");

/* checks whether a card owned by a side can be played/placed in a given slot */
GAME_FN(0x576200, CDECLCALL, uint32_t, Card_CanPlay_576200,
        (CardRef *card, uint32_t side, int32_t idx, int32_t param_4)) {
    uint32_t off = (uint32_t)idx * 0x90u + (side & 1u) * 0xd44u;
    uint32_t val = *(uint32_t *)(0xa55d74u + off) & 0xfffu;
    if (val == 0) return 0;

    uint32_t bit = 1u << (((side << 4) + (uint32_t)idx) & 31u);
    if (GAME_VAR(uint32_t, 0xa577f0) & bit) return 0;

    uint32_t v1 = (((uint32_t)idx * 0x90u) & 0xffff0000u) | (uint32_t)card->id;
    uint32_t r1 = CALL_CDECL(0x4025d0, v1);
    if ((uint16_t)r1 == 0x16) {
        if (CALL_CDECL(0x56c460, side, (uint32_t)idx) != 0) return 0;
    }

    if ((card->flags4 & 0x10) && param_4 != 0) {
        uint32_t need = 1u - ((((uint32_t)card->flags >> 14) & 1u) ^ ((uint32_t)card->flags & 1u));
        if (side == need && idx >= 5) {
            uint32_t r2 = CALL_CDECL(0x4025d0, val);
            if ((uint16_t)r2 == 0x15) {
                uint32_t id = CALL_CDECL(0x4022e0, val);
                if ((uint16_t)id != 0x2b1) return 0;
                if ((*(uint8_t *)(0xa55e00u + off) & 4) == 0) return 0;
            }
        }
    }
    return 1;
}
