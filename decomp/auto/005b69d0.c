#include "../decomp.h"

/* Per-player card scan state machine: advances scan phases and fills selection globals when a card matches. */
GAME_FN(0x5b69d0, CDECLCALL, uint32_t, sub_5b69d0, (void))
{
    uint32_t player;
    uint8_t state;

    player = (uint32_t)(GAME_VAR(uint8_t, 0xa577fa) & 1u);
    state = GAME_VAR(uint8_t, 0xa579a2);

    if (state == 0) {
        uint32_t p;
        for (p = 0x5dd8d0u; p < 0x5dd980u; p += 8u) {
            if (CALL_CDECL(0x5b5e00, player, p) != 0) {
                return 0;
            }
        }
        GAME_VAR(uint8_t, 0xa579a2) =
            (uint8_t)(GAME_VAR(uint8_t, 0xa579a2) + 1u);
    } else if (state == 2) {
        uint32_t count_base;
        uint32_t count;
        uint32_t base_idx;
        uint32_t i;

        count_base = 0xa55d68u + player * 0xd44u;
        count = GAME_VAR(uint8_t, count_base);
        if (count != 0) {
            base_idx = player * 0x351u;
            i = 0;
            for (;;) {
                uint32_t entry;
                uint32_t card;
                uint32_t id;
                uint32_t flag;
                int found;

                entry = GAME_VAR(uint32_t, 0xa56434u + (base_idx + i) * 4u);
                card = entry & 0xfffu;
                id = CALL_CDECL(0x4022e0, card) & 0xffffu;
                flag = 0;
                found = 0;

                if (id >= 0x2d6u && (id <= 0x2d8u || id == 0x2feu)) {
                    if (CALL_CDECL(0x5aee70, player, card, 1u) != 0) {
                        uint32_t r;
                        r = CALL_CDECL(0x5aae00, player, card);
                        if (r != 0) {
                            if ((r & 0x400u) == 0) {
                                flag = 1;
                            } else if ((r & 0x800u) == 0) {
                                flag = 0;
                            } else {
                                flag = CALL_CDECL(0x5ae270, player, card, 1u, 0u);
                            }
                            found = 1;
                        }
                    }
                }

                if (found) {
                    uint32_t entry2;
                    uint32_t computed;
                    uint16_t old0e;
                    uint16_t old0c;
                    uint8_t old0a;
                    uint32_t v04;

                    GAME_VAR(uint16_t, 0xa57808) =
                        (uint16_t)(GAME_VAR(uint16_t, 0xa57808) & 0x00ffu);
                    GAME_VAR(uint16_t, 0xa57802) = (uint16_t)card;

                    entry2 = GAME_VAR(uint32_t, 0xa56434u + (base_idx + i) * 4u);
                    computed = (((entry2 >> 12) & 1u) +
                                (((entry2 >> 24) & 0x7fu) << 1)) & 0xffu;

                    old0e = GAME_VAR(uint16_t, 0xa5780e);
                    GAME_VAR(uint16_t, 0xa5780e) =
                        (uint16_t)((old0e & 0xff00u) | computed);

                    old0c = GAME_VAR(uint16_t, 0xa5780c);
                    old0a = GAME_VAR(uint8_t, 0xa5780a);
                    GAME_VAR(uint16_t, 0xa5780a) =
                        (uint16_t)((uint32_t)old0a |
                                   (((player | 0x16u) & 0xffu) << 8));
                    GAME_VAR(uint16_t, 0xa5780c) =
                        (uint16_t)((old0c & 0xff00u) | (i & 0xffu));

                    v04 = (uint32_t)GAME_VAR(uint16_t, 0xa57804) & 0xff87u;
                    v04 |= (((flag != 0) ? 11u : 10u) & 0x0fu) << 3;
                    v04 |= 0x0006u;
                    GAME_VAR(uint16_t, 0xa57804) = (uint16_t)v04;

                    return 0;
                }

                i++;
                count = GAME_VAR(uint8_t, count_base);
                if ((int32_t)i >= (int32_t)count) {
                    break;
                }
            }
        }
        GAME_VAR(uint8_t, 0xa579a2) =
            (uint8_t)(GAME_VAR(uint8_t, 0xa579a2) + 1u);
        return 1;
    } else if (state != 1) {
        return 1;
    }

    /* State 1, also reached immediately after state 0 initialization. */
    {
        uint32_t count_base;
        uint32_t base_idx;
        uint32_t cur;
        uint32_t count;

        count_base = 0xa55d68u + player * 0xd44u;
        base_idx = player * 0x351u;
        cur = (uint32_t)(GAME_VAR(uint16_t, 0xa579a0) >> 8);
        count = GAME_VAR(uint8_t, count_base);

        if (cur < count) {
            for (;;) {
                uint32_t entry;
                uint32_t card;
                uint32_t w;
                uint16_t nw;

                cur = (uint32_t)(GAME_VAR(uint16_t, 0xa579a0) >> 8);
                entry = GAME_VAR(uint32_t, 0xa56434u + (base_idx + cur) * 4u);
                card = entry & 0xfffu;

                if (CALL_CDECL(0x570a10, player, card) != 0 &&
                    CALL_CDECL(0x5b0380, player, card) != 0 &&
                    CALL_CDECL(0x5685c0, card) == 0) {
                    uint32_t flag;
                    uint32_t r;
                    uint32_t id;
                    int matched;

                    flag = 0;
                    r = CALL_CDECL(0x4025d0, card) & 0xffffu;
                    if (r == 0x15u) {
                        flag = 1;
                    } else if (r == 0x16u) {
                        if ((CALL_CDECL(0x402700, card) & 0xffffu) == 5u) {
                            flag = 1;
                        } else if (CALL_CDECL(0x5699c0, 0x49cu) != 0) {
                            flag = 1;
                        }
                    }

                    {
                        uint32_t cur12;
                        uint32_t e12;
                        cur12 = (uint32_t)(GAME_VAR(uint16_t, 0xa579a0) >> 8);
                        e12 = GAME_VAR(uint32_t, 0xa56434u + (base_idx + cur12) * 4u);
                        if (((e12 >> 12) & 1u) != player) {
                            flag = 0;
                        }
                    }

                    id = CALL_CDECL(0x4022e0, card) & 0xffffu;
                    matched = 0;
                    if (id == 0x136u) {
                        matched = 1;
                    } else if (id == 0x49bu) {
                        matched = 0;
                    } else if (flag != 0) {
                        matched = 1;
                    }

                    if (matched) {
                        uint32_t curout;
                        uint32_t e3;
                        uint32_t computed;
                        uint16_t old0e;
                        uint32_t saved04;
                        uint8_t old0a;
                        uint8_t old0d;

                        GAME_VAR(uint16_t, 0xa57808) =
                            (uint16_t)(GAME_VAR(uint16_t, 0xa57808) & 0x00ffu);
                        GAME_VAR(uint16_t, 0xa57802) = (uint16_t)card;

                        curout = (uint32_t)(GAME_VAR(uint16_t, 0xa579a0) >> 8);
                        e3 = GAME_VAR(uint32_t, 0xa56434u + (base_idx + curout) * 4u);
                        computed = (((e3 >> 12) & 1u) +
                                    (((e3 >> 24) & 0x7fu) << 1)) & 0xffu;

                        old0e = GAME_VAR(uint16_t, 0xa5780e);
                        GAME_VAR(uint16_t, 0xa5780e) =
                            (uint16_t)((old0e & 0xff00u) | computed);

                        saved04 = (uint32_t)GAME_VAR(uint16_t, 0xa57804);
                        old0a = GAME_VAR(uint8_t, 0xa5780a);
                        old0d = GAME_VAR(uint8_t, 0xa5780d);

                        GAME_VAR(uint16_t, 0xa5780a) =
                            (uint16_t)((uint32_t)old0a |
                                       (((player | 0x16u) & 0xffu) << 8));
                        GAME_VAR(uint16_t, 0xa5780c) =
                            (uint16_t)(((uint32_t)old0d << 8) |
                                       (curout & 0xffu));
                        GAME_VAR(uint16_t, 0xa57804) =
                            (uint16_t)((saved04 & 0xffa7u) | 0x0026u);

                        return 0;
                    }
                }

                w = (uint32_t)GAME_VAR(uint16_t, 0xa579a0);
                nw = (uint16_t)(((w & 0xff00u) + 0x0100u) ^ (w & 0x00ffu));
                GAME_VAR(uint16_t, 0xa579a0) = nw;
                cur = (uint32_t)(nw >> 8);
                count = GAME_VAR(uint8_t, count_base);
                if (cur >= count) {
                    break;
                }
            }
        }

        GAME_VAR(uint8_t, 0xa579a2) =
            (uint8_t)(GAME_VAR(uint8_t, 0xa579a2) + 1u);
        return 0;
    }
}
