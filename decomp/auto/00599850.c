#include "../decomp.h"

typedef struct CardQuery CardQuery;
struct CardQuery {
    uint16_t id;    /* 0x00 */
    uint8_t flags;  /* 0x02 */
    uint8_t pad;    /* 0x03 */
};
_Static_assert(offsetof(CardQuery, id) == 0, "CardQuery.id");
_Static_assert(offsetof(CardQuery, flags) == 2, "CardQuery.flags");

/* validates a card (id and side) against the global table at 0x5ed060 and per-side lists */
GAME_FN(0x599850, CDECLCALL, uint32_t, sub_599850, (CardQuery *q)) {
    int idx;
    uint32_t entry;
    uint32_t e;

    if (CALL_CDECL(0x570b40, (uint32_t)(q->flags & 1)) == 0)
        return 0;
    if (CALL_CDECL(0x5699c0, 0x58a) != 0)
        return 0;

    if ((GAME_VAR(uint32_t, 0x5ed060) & 0x1fff) == 0)
        return 0;

    idx = 0;
    for (;;) {
        uint16_t wanted = (uint16_t)CALL_CDECL(0x4022e0, (uint32_t)q->id);
        entry = GAME_VAR(uint32_t, 0x5ed060 + (uint32_t)idx * 4);
        if ((uint16_t)((entry >> 13) & 0x1fff) == wanted)
            break;
        idx++;
        if ((GAME_VAR(uint32_t, 0x5ed060 + (uint32_t)idx * 4) & 0x1fff) == 0)
            return 0;
    }

    if (CALL_CDECL(0x598f30, (uint32_t)(q->flags & 1), (uint32_t)idx) == 0)
        return 0;

    if ((int32_t)CALL_CDECL(0x56a030, (uint32_t)(q->flags & 1)) < 0) {
        int i;
        for (i = 0; i < 5; i++) {
            uint32_t s = (uint32_t)(q->flags & 1);
            if ((GAME_VAR(uint32_t, 0xa55d74 + s * 0xd44u + (uint32_t)i * 0x90u) & 0xfff) != 0) {
                uint8_t lo;
                entry = GAME_VAR(uint32_t, 0x5ed060 + (uint32_t)idx * 4);
                GAME_VAR(uint8_t, 0xa55c8c) = 0xff;
                lo = GAME_VAR(uint8_t, 0xa55c8a);
                GAME_VAR(uint16_t, 0xa55c8a) =
                    (uint16_t)(lo | (((entry >> 26) & 0x3fu) << 8));
                if (CALL_CDECL(0x599140, (uint32_t)q, (uint32_t)(q->flags & 1), 0, (uint32_t)i) != 0) {
                    if (CALL_CDECL(0x569e10, (uint32_t)(q->flags & 1), (uint32_t)i) != 0)
                        return 1;
                }
            }
        }
        return 0;
    }

    e = GAME_VAR(uint32_t, 0x5ed060 + (uint32_t)idx * 4);
    {
        uint32_t intid = CALL_CDECL(0x402460, e & 0x1fff);
        uint32_t r1 = CALL_CDECL(0x598ff0, (uint32_t)(q->flags & 1), intid);
        uint32_t r2 = CALL_CDECL(0x5990a0, (uint32_t)(q->flags & 1));
        uint32_t cnt = GAME_VAR(uint32_t, 0x5ed060 + (uint32_t)idx * 4) >> 26;
        uint32_t sum = r1 + r2;
        return (uint32_t)((int32_t)sum >= (int32_t)cnt);
    }
}
