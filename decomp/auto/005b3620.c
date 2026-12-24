#include "../decomp.h"

typedef struct CardAction CardAction;
struct CardAction {
    uint16_t id;        /* 0x00 */
    uint16_t code;      /* 0x02 */
    uint16_t attr;      /* 0x04 */
    uint8_t  rest[14];  /* 0x06 */
};
_Static_assert(offsetof(CardAction, id) == 0x00, "CardAction.id");
_Static_assert(offsetof(CardAction, code) == 0x02, "CardAction.code");
_Static_assert(offsetof(CardAction, attr) == 0x04, "CardAction.attr");
_Static_assert(offsetof(CardAction, rest) == 0x06, "CardAction.rest");
_Static_assert(sizeof(CardAction) == 0x14, "CardAction.size");

static uint32_t ExtractEntryValue(uint32_t entry) {
    return ((entry >> 12) & 1u) + (((entry >> 24) & 0x7fu) * 2u);
}

static void InitCardAction(CardAction *a, uint32_t id, uint32_t code, uint32_t entry) {
    uint32_t i;
    a->id = (uint16_t)id;
    a->code = (uint16_t)code;
    a->attr = (uint16_t)((ExtractEntryValue(entry) << 5) & 0x1fe0u);
    for (i = 0; i < 14u; ++i) a->rest[i] = 0;
}

static void CommitScanSuccess(uint32_t idx, uint32_t entryAddr, uint32_t player, uint32_t id) {
    uint32_t entry;
    uint32_t val;
    uint32_t old0a;
    uint32_t cx;
    uint32_t old0c;
    uint32_t rem;
    uint32_t v4;
    uint16_t dx0e;
    uint16_t dx0c;
    uint8_t old0e;
    int32_t s;
    uint32_t q;

    GAME_VAR(uint16_t, 0xa57808) = (uint16_t)(GAME_VAR(uint16_t, 0xa57808) & 0x00ffu);
    GAME_VAR(uint16_t, 0xa57802) = (uint16_t)id;

    entry = GAME_VAR(uint32_t, entryAddr);
    val = ExtractEntryValue(entry);

    old0e = GAME_VAR(uint8_t, 0xa5780e);
    dx0e = (uint16_t)((val ^ (uint32_t)old0e) & 0xffu);
    GAME_VAR(uint16_t, 0xa5780e) = (uint16_t)(GAME_VAR(uint16_t, 0xa5780e) ^ dx0e);

    s = (int32_t)idx;
    q = (uint32_t)(s / 5);
    old0a = GAME_VAR(uint8_t, 0xa5780a);
    cx = ((player & 1u) << 8) | old0a;
    cx ^= (q * 5u) << 9;
    GAME_VAR(uint16_t, 0xa5780a) = (uint16_t)cx;

    rem = (uint32_t)(s % 5);
    old0c = GAME_VAR(uint8_t, 0xa5780c);
    dx0c = (uint16_t)(((rem & 0xffu) ^ old0c) & 0xffu);
    GAME_VAR(uint16_t, 0xa5780c) = (uint16_t)(GAME_VAR(uint16_t, 0xa5780c) ^ dx0c);

    v4 = GAME_VAR(uint32_t, 0xa57804);
    v4 = (v4 & 0xff9fu) | 0x1au;
    GAME_VAR(uint16_t, 0xa57804) = (uint16_t)v4;
}

/* Selects and commits a card action for a player, updating the current-card globals. */
GAME_FN(0x5b3620, CDECLCALL, uint32_t, sub_5b3620,
        (uint32_t player, uint32_t card, uint32_t arg3)) {
    uint32_t id;
    uint32_t count;
    uint32_t p;
    int32_t i;

    id = CALL_CDECL(0x402460, (uint32_t)GAME_VAR(uint16_t, card)) & 0xffffu;

    if (CALL_CDECL(0x598c40, player, 5u, id) != 0) {
        return 0;
    }

    count = GAME_VAR(uint32_t, 0xa55c80) & 0xffffu;
    if ((int32_t)count > 0) {
        p = 0xa55b40u;
        i = 0;
        do {
            if (((uint32_t)(GAME_VAR(uint8_t, p + 2) & 1u)) == player) {
                if (GAME_VAR(uint16_t, p) == (uint16_t)id) {
                    return 0;
                }
            }
            ++i;
            p += 0x14u;
        } while (i < (int32_t)count);
    }

    if (CALL_CDECL(0x402690, id) != 0) {
        uint32_t pbit = player & 1u;
        uint32_t poff = pbit * 0xd44u;
        uint32_t ptr = 0xa55d74u + poff;
        int32_t idx;

        for (idx = 0; idx <= 4; ++idx, ptr += 0x90u) {
            uint32_t entry = GAME_VAR(uint32_t, ptr);
            CardAction act;

            if ((entry & 0xfffu) != id) continue;
            if ((GAME_VAR(uint8_t, ptr + 6) & 2u) == 0) continue;

            InitCardAction(&act, id,
                           pbit | (((uint32_t)idx & 0x1fu) << 1), entry);

            if (CALL_CDECL(0x57e490, (uint32_t)&act, arg3) == 0) continue;
            if (CALL_CDECL(GAME_VAR(uint32_t, card + 4), (uint32_t)&act, arg3) == 0) continue;

            CommitScanSuccess((uint32_t)idx, ptr, player, id);
            return 1;
        }
        return 0;
    } else {
        uint32_t pbit = player & 1u;
        uint32_t poff = pbit * 0xd44u;
        uint32_t ptr = 0xa56044u + poff;
        int32_t idx;

        for (idx = 5; idx <= 10; ++idx, ptr += 0x90u) {
            uint32_t entry = GAME_VAR(uint32_t, ptr);
            CardAction act;
            uint32_t helperret;

            if ((entry & 0xfffu) != id) continue;

            InitCardAction(&act, id,
                           pbit | (((uint32_t)idx & 0x1fu) << 1), entry);

            if ((GAME_VAR(uint8_t, ptr + 6) & 2u) != 0) {
                helperret = CALL_CDECL(0x57e490, (uint32_t)&act, arg3);
            } else {
                helperret = CALL_CDECL(0x57e650, (uint32_t)&act, arg3);
            }
            if (helperret == 0) continue;
            if (CALL_CDECL(GAME_VAR(uint32_t, card + 4), (uint32_t)&act, arg3) == 0) continue;

            CommitScanSuccess((uint32_t)idx, ptr, player, id);
            return 1;
        }

        {
            uint32_t raw = GAME_VAR(uint16_t, card);
            int32_t found = (int32_t)CALL_CDECL(0x56d340, player, raw);
            uint32_t tblIndex;
            uint32_t entryAddr;
            uint32_t entry;
            CardAction act;

            if (found < 0) return 0;

            tblIndex = (uint32_t)found + pbit * 0x351u;
            entryAddr = 0xa56434u + tblIndex * 4u;
            entry = GAME_VAR(uint32_t, entryAddr);

            InitCardAction(&act, id, pbit | 0x16u, entry);

            if (CALL_CDECL(0x57e650, (uint32_t)&act, arg3) == 0) return 0;
            if (CALL_CDECL(GAME_VAR(uint32_t, card + 4), (uint32_t)&act, arg3) == 0) return 0;

            GAME_VAR(uint16_t, 0xa57808) =
                (uint16_t)(GAME_VAR(uint16_t, 0xa57808) & 0x00ffu);
            GAME_VAR(uint16_t, 0xa57802) = (uint16_t)id;

            {
                uint32_t entry2 = GAME_VAR(uint32_t, entryAddr);
                uint32_t val = ExtractEntryValue(entry2);
                uint8_t old0e = GAME_VAR(uint8_t, 0xa5780e);
                uint16_t dx0e = (uint16_t)((val ^ (uint32_t)old0e) & 0xffu);
                uint8_t old0c = GAME_VAR(uint8_t, 0xa5780c);
                uint8_t old0a = GAME_VAR(uint8_t, 0xa5780a);
                uint32_t v4 = GAME_VAR(uint32_t, 0xa57804);
                uint16_t ax0a = (uint16_t)(
                    (((uint32_t)((player & 1u) | 0x16u)) << 8) | (uint32_t)old0a
                );
                uint16_t dx0c = (uint16_t)(
                    ((((uint32_t)found) & 0xffu) ^ (uint32_t)old0c) & 0xffu
                );

                GAME_VAR(uint16_t, 0xa5780a) = ax0a;
                GAME_VAR(uint16_t, 0xa5780e) =
                    (uint16_t)(GAME_VAR(uint16_t, 0xa5780e) ^ dx0e);
                GAME_VAR(uint16_t, 0xa5780c) =
                    (uint16_t)(GAME_VAR(uint16_t, 0xa5780c) ^ dx0c);

                v4 = (v4 & 0xff9fu) | 0x1au;
                GAME_VAR(uint16_t, 0xa57804) = (uint16_t)v4;
            }

            return 1;
        }
    }
}
