#include "../decomp.h"

/* tries to place/play a card depending on the counter byte at 0xa55c8e, card flags and a slot lookup */
typedef struct CardSlot CardSlot;
struct CardSlot {
    uint16_t id;    /* 0x00 */
    uint16_t flags; /* 0x02 */
    uint16_t bits;  /* 0x04 */
};
_Static_assert(offsetof(CardSlot, id) == 0 && offsetof(CardSlot, flags) == 2 && offsetof(CardSlot, bits) == 4, "CardSlot");

GAME_FN(0x595360, CDECLCALL, uint32_t, sub_595360, (CardSlot *a, CardSlot *b)) {
    if (GAME_VAR(uint8_t, 0xa55c8e) == 0) {
        a->bits &= 0x1fff;
        uint32_t bit = (((uint32_t)GAME_VAR(uint8_t, 0xa54e5c) >> 1) & 3) >> (a->flags & 1);
        if ((bit & 1) == 0) {
            uint32_t buf = (uint32_t)((uint8_t *)guest_frame() + 0x14);
            uint32_t id = CALL_CDECL(0x402290, (uint32_t)b->id);
            CALL_CDECL(0x5bdf40, buf, 0x8a, id);
            CALL_CDECL(0x5bf800, buf);
        }
        uint32_t al = GAME_VAR(uint8_t, 0xa55c8e);
        uint32_t val = ((al + 1) & 0xff) ^ al;
        GAME_VAR(uint16_t, 0xa55c8e) ^= (uint16_t)val;
        return 0;
    }

    uint32_t id = CALL_CDECL(0x4022e0, (uint32_t)a->id) & 0xffff;
    uint32_t esi_val;
    if (id == 0x431) {
        esi_val = 0xf000f0;
    } else if (id == 0x525) {
        esi_val = 0xf0;
    } else {
        esi_val = ORIG_STACK(uint32_t, 0x10);
    }

    uint32_t bit = ((((uint32_t)GAME_VAR(uint8_t, 0xa54e5c) >> 1) & 3) >> (a->flags & 1)) & 1;
    if (bit != 0) {
        for (uint32_t ebx = 0; ebx < 2; ebx++) {
            uint32_t edi = (uint32_t)(((uint32_t)a->flags & 1) ^ ebx);
            for (uint32_t i = 0; i < 5; i++) {
                if (CALL_CDECL(0x582520, (uint32_t)b, edi, i) != 0) {
                    CALL_CDECL(0x592a90, (uint32_t)a, edi, i);
                    return 1;
                }
            }
            if ((CALL_CDECL(0x4022e0, (uint32_t)a->id) & 0xffff) == 0x525) {
                return 1;
            }
        }
        return 1;
    }

    CALL_CDECL(0x5929d0);
    if (CALL_CDECL(0x5aa440, esi_val) != 0) {
        uint32_t t0 = GAME_VAR(uint32_t, 0xa55048);
        uint32_t t1 = GAME_VAR(uint32_t, 0xa5504c);
        uint32_t t2 = GAME_VAR(uint32_t, 0xa55044);
        uint32_t sum = t1 + t0;
        if (CALL_CDECL(0x582520, (uint32_t)b, t2, sum) != 0) {
            if (CALL_CDECL(0x592b00, (uint32_t)a, t2, sum) != 0) {
                return 1;
            }
        }
    }
    if ((GAME_VAR(uint32_t, 0xa54e54) & 0x102) != 0) {
        uint32_t al = GAME_VAR(uint8_t, 0xa55c8e);
        uint32_t val = ((al - 1) & 0xff) ^ al;
        GAME_VAR(uint16_t, 0xa55c8e) ^= (uint16_t)val;
    }
    return 0;
}
