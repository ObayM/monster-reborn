#include "../decomp.h"

static uint32_t StrLenConst_5f23d4(void) {
    const uint8_t *s = (const uint8_t *)ADDR(String_Blank);
    uint32_t n = 0;
    while (s[n] != 0) n++;
    return n;
}

/* Sets up mode, resets the UI lists and rebuilds the per-page list/string data. */
GAME_FN(0x463d60, THISCALL, void, DeckTable_Load, (uint8_t *b, uint32_t mode, uint32_t flag8)) {
    uint8_t *frame = (uint8_t *)guest_frame();
    int32_t *p_idx = (int32_t *)(frame + 0x10);
    int32_t *p_cnt = (int32_t *)(frame + 0x14);
    uint32_t *p_tmp = (uint32_t *)(frame + 0x18);
    uint32_t *p_argslot = (uint32_t *)(frame + 0x2c);

    *p_idx = 0;
    *p_cnt = 4;
    FIELD(uint32_t, b, 0x8ec) = mode;

    if (mode == 1) {
        uint32_t obj = CALL(Mem_Alloc, 0x3f8);
        *p_argslot = obj;
        uint32_t newp;
        if (obj != 0) newp = CALL(SideBalance_Construct, obj);
        else newp = 0;
        {
            uint32_t vt = FIELD(uint32_t, b, 0xa58);
            uint32_t m = (uint32_t)(b + 0xa58);
            CALL_THIS(FIELD(uint32_t, (void *)vt, 4), m);
            if (newp != 0) {
                FIELD(uint32_t, b, 0xa5c) = newp;
                FIELD(uint32_t, b, 0xa64) = m;
                FIELD(uint32_t, b, 0xa60) = m;
            }
        }
        *p_cnt = 3;
    }

    DeckTable_PointedTile = (CardTile *)(0);
    DeckTable_ShowPointed = 0;
    CALL(DeckTable_Clear, b);
    DeckTable_SelectedTile = 0;
    FIELD(uint32_t, b, 0xbf4) = 0;
    FIELD(uint8_t, b, 0x208) = 0;
    *p_idx = 0;

    if (*p_cnt > 0) {
        do {
            int32_t cur = *p_idx;
            if ((uint32_t)cur > 3u) goto dflt;

            if (cur == 0) {
                int32_t n = (int32_t)(GAME_VAR(uint32_t, ADDR(Deck_MainCount)) & 0xffffu);
                CALL(DeckTable_ReserveRow, b, 0, (uint32_t)n);
                if (n > 0) {
                    uint32_t p = ADDR(Deck_Main);
                    do {
                        uint32_t id = (uint32_t)GAME_VAR(uint16_t, p);
                        CALL(DeckTable_AddTile, b, id, (uint32_t)p_idx, 1);
                        p += 2;
                        n--;
                    } while (n != 0);
                }
                CALL(DeckTable_ResetSort, b, 0);
            } else if (cur == 1) {
                int32_t n = (int32_t)(uint32_t)Deck_SideCount;
                CALL(DeckTable_ReserveRow, b, 1, (uint32_t)n);
                if (n > 0) {
                    uint32_t p = ADDR(Deck_Side);
                    do {
                        uint32_t id = (uint32_t)GAME_VAR(uint16_t, p);
                        CALL(DeckTable_AddTile, b, id, (uint32_t)p_idx, 1);
                        p += 2;
                        n--;
                    } while (n != 0);
                }
                CALL(DeckTable_ResetSort, b, 1);
            } else if (cur == 2) {
                int32_t n = (int32_t)(GAME_VAR(uint32_t, ADDR(Deck_FusionCount)) & 0xffffu);
                CALL(DeckTable_ReserveRow, b, 2, (uint32_t)n);
                if (n > 0) {
                    uint32_t p = ADDR(Deck_Fusion);
                    do {
                        uint32_t id = (uint32_t)GAME_VAR(uint16_t, p);
                        CALL(DeckTable_AddTile, b, id, (uint32_t)p_idx, 1);
                        p += 2;
                        n--;
                    } while (n != 0);
                }
                CALL(DeckTable_ResetSort, b, 2);
            } else {
                int32_t cnt = 0;
                uint32_t p = ADDR(Trunk_CardFlags);
                do {
                    if (GAME_VAR(uint8_t, p) != 0) cnt++;
                    p += 2;
                } while ((int32_t)p < ADDR(Trunk_CardFlagsEnd));
                CALL(DeckTable_ReserveLists, b, 3, (uint32_t)cnt);

                uint32_t idx = 1;
                p = ADDR(Trunk_CardFlags);
                do {
                    if (GAME_VAR(uint8_t, p) != 0) {
                        uint16_t a = (uint16_t)CALL(CardPack_GetEntry, (int32_t)idx);
                        uint32_t rnd = CALL(CardPack_GetMaskUpTo);
                        if ((uint16_t)(a & (uint16_t)rnd) != 0) {
                            uint32_t w = (uint32_t)GAME_VAR(uint16_t, p);
                            uint32_t v = (w & 0xffu) - ((w >> 12) & 3u) - ((w >> 10) & 3u) - ((w >> 8) & 3u);
                            CALL(DeckTable_AppendTrunkEntry, b, (uint32_t)(*p_idx), idx, v);
                        }
                    }
                    p += 2;
                    idx++;
                } while ((int32_t)p < ADDR(Trunk_CardFlagsEnd));

                if ((uint8_t)flag8 != 0) {
                    CALL(DeckTable_SortListSimple, b, (uint32_t)(*p_idx), 7, 1, 0);
                    CALL(DeckTable_FilterList, b, 3, 0xffffffffu);
                    CALL(DeckTable_SortList, b, 3, 1, 0, 0xffffffffu, 0xffffffffu, 0xffffffffu, 0);
                }

                {
                    int32_t i = 0;
                    uint32_t k = 0;
                    for (;;) {
                        int32_t ci = *p_idx;
                        uint32_t ooff = (((uint32_t)ci) + 0xbu) << 4;
                        int32_t beg = FIELD(int32_t, b, ooff + 4);
                        int32_t end = FIELD(int32_t, b, ooff + 8);
                        int32_t lim;
                        if (beg != 0 && (int32_t)(((uint32_t)end - (uint32_t)beg) & 0xfffffff0u) > 0xa0) {
                            lim = 10;
                        } else if (beg == 0) {
                            lim = 0;
                        } else {
                            lim = ((int32_t)((uint32_t)end - (uint32_t)beg)) >> 4;
                        }
                        if (i >= lim) break;
                        {
                            uint32_t t = FIELD(uint32_t, b, (((uint32_t)ci) << 4) + 0xb4u);
                            uint32_t u = FIELD(uint32_t, (void *)t, k + 4u);
                            uint32_t first = FIELD(uint32_t, (void *)u, 0);
                            CALL(DeckTable_AddTile, b, first, (uint32_t)p_idx, 0);
                        }
                        i++;
                        k += 0x10;
                    }
                }

                {
                    int32_t i = 0;
                    for (;;) {
                        int32_t ci = *p_idx;
                        uint32_t ooff = (((uint32_t)ci) + 0xbu) << 4;
                        int32_t beg = FIELD(int32_t, b, ooff + 4);
                        int32_t end = FIELD(int32_t, b, ooff + 8);
                        int32_t sz;
                        int32_t lim;
                        if (beg == 0) sz = 0;
                        else sz = ((int32_t)((uint32_t)end - (uint32_t)beg)) >> 4;
                        {
                            uint32_t d = 10u - (uint32_t)sz;
                            if ((int32_t)d > 0) {
                                if (beg == 0) lim = 10;
                                else lim = 10 - (((int32_t)((uint32_t)end - (uint32_t)beg)) >> 4);
                            } else {
                                lim = 0;
                            }
                        }
                        if (i >= lim) break;
                        CALL(DeckTable_AddTile, b, 0, (uint32_t)p_idx, 0);
                        i++;
                    }
                }

                CALL(DeckTable_LayoutRow, b, (uint32_t)(*p_idx));
            }

            if (*p_idx == 3) {
                uint32_t len, p, cap;
                FIELD(uint32_t, b, 0x960) = (uint32_t)(b + 0xe0);
                FIELD(uint32_t, b, 0x948) = 0;
                len = StrLenConst_5f23d4();
                *p_argslot = len;
                if (len > 0xfffffffdu) CALL(String_ThrowLengthError);

                p = FIELD(uint32_t, b, 0x950);
                if (p != 0) {
                    uint8_t rc = *((uint8_t *)p - 1);
                    if (rc != 0 && rc != 0xff) {
                        if (len != 0) goto a_realloc;
                        *((uint8_t *)p - 1) = (uint8_t)(rc - 1);
                        CALL(String_Tidy, (uint32_t)(b + 0x94c), 0);
                        FIELD(uint32_t, b, 0x95c) = 1;
                        goto next;
                    }
                }
                if (len == 0) {
                    CALL(String_Tidy, (uint32_t)(b + 0x94c), 1);
                    FIELD(uint32_t, b, 0x95c) = 1;
                    goto next;
                }
                cap = FIELD(uint32_t, b, 0x958);
                if (cap > 0x1fu || cap < len) {
                    CALL(String_Tidy, (uint32_t)(b + 0x94c), 1);
                } else {
                    goto a_copy;
                }
            a_realloc:
                CALL(String_Grow, (uint32_t)(b + 0x94c), len);
            a_copy:
                {
                    uint32_t dest = FIELD(uint32_t, b, 0x950);
                    uint32_t n = *p_argslot;
                    const uint8_t *src = (const uint8_t *)ADDR(String_Blank);
                    uint32_t j;
                    uint8_t *dp = (uint8_t *)dest;
                    for (j = 0; j < n; j++) dp[j] = src[j];
                    dest = FIELD(uint32_t, b, 0x950);
                    FIELD(uint32_t, b, 0x954) = n;
                    ((uint8_t *)dest)[n] = 0;
                    FIELD(uint32_t, b, 0x95c) = 1;
                }
            } else {
                goto dflt;
            }
            goto next;

        dflt:
            {
                int32_t ci = *p_idx;
                uint32_t sp_off = ((uint32_t)ci) * 28u + 0x8f4u;
                uint32_t sp_addr = (uint32_t)b + sp_off;
                uint32_t str_addr = sp_addr + 4u;
                uint32_t len, p, cap;

                *p_tmp = sp_addr;
                FIELD(uint32_t, b, sp_off + 0x18u) = (uint32_t)b + ((((uint32_t)ci) + 2u) << 4);
                FIELD(uint32_t, b, sp_off) = 0;

                len = StrLenConst_5f23d4();
                *p_argslot = len;
                if (len > 0xfffffffdu) CALL(String_ThrowLengthError);

                p = FIELD(uint32_t, b, sp_off + 8u);
                if (p != 0) {
                    uint8_t rc = *((uint8_t *)p - 1);
                    if (rc != 0 && rc != 0xff) {
                        if (len != 0) goto d_realloc;
                        *((uint8_t *)p - 1) = (uint8_t)(rc - 1);
                        FIELD(uint32_t, b, sp_off + 8u) = 0;
                        FIELD(uint32_t, b, sp_off + 0xcu) = 0;
                        FIELD(uint32_t, b, sp_off + 0x10u) = 0;
                        goto d_done;
                    }
                }
                if (len == 0) {
                    CALL(String_Tidy, str_addr, 1);
                    goto d_done;
                }
                cap = FIELD(uint32_t, b, sp_off + 0x10u);
                if (cap > 0x1fu || cap < len) {
                    CALL(String_Tidy, str_addr, 1);
                } else {
                    goto d_copy;
                }
            d_realloc:
                CALL(String_Grow, str_addr, len);
            d_copy:
                {
                    uint32_t dest = FIELD(uint32_t, b, sp_off + 8u);
                    uint32_t n = *p_argslot;
                    const uint8_t *src = (const uint8_t *)ADDR(String_Blank);
                    uint32_t j;
                    uint8_t *dp = (uint8_t *)dest;
                    for (j = 0; j < n; j++) dp[j] = src[j];
                    dest = FIELD(uint32_t, b, sp_off + 8u);
                    FIELD(uint32_t, b, sp_off + 0xcu) = n;
                    ((uint8_t *)dest)[n] = 0;
                }
            d_done:
                FIELD(uint32_t, b, sp_off + 0x14u) = 0;
            }

        next:
            *p_idx = *p_idx + 1;
        } while (*p_idx < *p_cnt);
    }

    {
        int32_t i = 0;
        do {
            CALL(DeckTable_ArrangeRow, b, i, 1, 0);
            i++;
        } while (i < 3);
    }
}
