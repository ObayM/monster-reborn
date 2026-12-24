#include "../decomp.h"

typedef struct CardRec CardRec;
struct CardRec {
    uint16_t id;       /* 0x00 */
    uint8_t pad02[2];  /* 0x02 */
    uint8_t flags;     /* 0x04 */
    uint8_t pad05[11]; /* 0x05 */
    uint16_t zone;     /* 0x10  bits 8..: side, bits 9..12: slot */
};
_Static_assert(offsetof(CardRec, id) == 0x00 &&
               offsetof(CardRec, flags) == 0x04 &&
               offsetof(CardRec, zone) == 0x10, "CardRec");

/* checks a duel card against the rule table and conditionally invokes the bit-flag test */
GAME_FN(0x58d380, CDECLCALL, uint32_t, sub_58d380, (CardRec *card)) {
    uint16_t z = card->zone;
    uint32_t player = (z >> 8) & 1u;
    uint32_t slot = (z >> 9) & 0xfu;

    if (card->flags & 4) {
        return 0;
    }

    uint32_t off = 0x90u * slot + 0xd44u * player;
    uint32_t tv = *(uint32_t *)(0xa55d74u + off);
    if ((tv & 0xfffu) == 0) {
        return tv & 0xffff0000u;
    }
    if ((*(uint8_t *)(0xa55d7au + off) & 2) == 0) {
        return tv & 0xffff0000u;
    }
    uint32_t computed = ((tv >> 12) & 1u) + ((tv >> 24) & 0x7fu) * 2u;
    if (computed != (uint32_t)(z & 0xffu)) {
        return 0;
    }

    uint32_t id = CALL_CDECL(0x4022e0u, (uint32_t)card->id) & 0xffffu;
    if (id == 0x2a8u) {
        int32_t v = (int32_t)CALL_CDECL(0x56f6b0u, player, slot);
        if (v <= 0x1f4) {
            uint32_t res = CALL_CDECL(0x577880u, card, player, slot);
            return res & 0xffff0000u;
        }
        return 0;
    }
    if (id == 0x2a9u) {
        int32_t v = (int32_t)CALL_CDECL(0x56f690u, player, slot);
        if (v <= 0x1f4) {
            uint32_t res = CALL_CDECL(0x577880u, card, player, slot);
            return res & 0xffff0000u;
        }
        return 0;
    }
    if (id == 0x3eau) {
        int32_t v = (int32_t)CALL_CDECL(0x56f690u, player, slot);
        if (v >= 0x3e8) {
            uint32_t res = CALL_CDECL(0x577880u, card, player, slot);
            return res & 0xffff0000u;
        }
        return 0;
    }
    {
        uint32_t res = CALL_CDECL(0x577880u, card, player, slot);
        return res & 0xffff0000u;
    }
}
