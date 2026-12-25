#include "../decomp.h"

GAME_FN(0x5af600, CDECLCALL, uint32_t, Cpu_ChooseFromSelection, (uint32_t param_1, uint32_t param_2)) {
    uint32_t count = GAME_VAR(uint32_t, ADDR(Selection_Count)) & 0xffff;
    uint32_t *cards = (uint32_t *)ADDR(Selection_Cards);
    uint32_t r, id, i, j, cid, v1, v2, val, w;
    uint32_t cand, bestVal, validCount, best2, bestIdx, bit;
    int32_t maxOut1, maxOut2, best, k;
    int32_t out[3];

    if (count == 0) return 0xffffffff;

    if (CALL(Player_HasKindAnywhere, param_1, 0x14) != 0) {
        id = CALL(Card_Kind, param_2) & 0xffff;
        if (id > 0x447) {
            if ((uint32_t)(id - 0x45c) <= 0x2c) {
                if (id == 0x45c || id == 0x487 || id == 0x488) goto case_45c;
                if (id == 0x463) goto case_41e;
                if (id == 0x47b) goto case_47b;
            }
            goto main_filter;
        }
        if (id == 0x447) goto case_45c;
        if (id > 0x3f0) {
            if (id == 0x41e) goto case_41e;
            if (id == 0x439) goto case_439;
            goto main_filter;
        }
        if (id == 0x3f0) goto case_45c;
        if (id == 0x2f || id == 0x23d) goto case_47b;
        goto main_filter;
    }
    goto main_filter;

case_45c:
    r = CALL(Selection_FindKindOf, param_1, 0x2f);
    if ((int32_t)r >= 0) return r;
    r = CALL(Selection_FindKindOf, param_1, 0x23d);
    if ((int32_t)r >= 0) return r;
    goto main_filter;

case_47b:
    r = CALL(Selection_FindKind, 0x10);
    if ((int32_t)r >= 0) return r;
    r = CALL(Selection_FindKind, 0x11);
    if ((int32_t)r >= 0) return r;
    r = CALL(Selection_FindKind, 0x12);
    if ((int32_t)r >= 0) return r;
    r = CALL(Selection_FindKind, 0x13);
    if ((int32_t)r >= 0) return r;
    r = CALL(Selection_FindKind, 0x14);
    if ((int32_t)r >= 0) return r;
    goto main_filter;

case_41e:
    r = CALL(Selection_FindKindOf, param_1, 0x2f);
    if ((int32_t)r >= 0) return r;
    r = CALL(Selection_FindKindOf, param_1, 0x23d);
    if ((int32_t)r >= 0) return r;
    return CALL(Selection_FindOther, 0x14);

case_439:
    r = CALL(Selection_FindKind, 0x11);
    if ((int32_t)r >= 0) return r;
    r = CALL(Selection_FindKind, 0x12);
    if ((int32_t)r >= 0) return r;
    r = CALL(Selection_FindKind, 0x13);
    if ((int32_t)r >= 0) return r;
    return CALL(Selection_FindOther, 0x14);

main_filter:
    id = CALL(Card_Kind, param_2) & 0xffff;
    if (id > 0x443) {
        if (id > 0x5ef) {
            if (id == 0x5fc) goto min_select;
            goto filter_select;
        }
        if (id >= 0x5ea) goto min_select;
        if (id != 0x45c) goto filter_select;
        if (CALL(Field_CountActiveBoth, 0x47f) != 0) goto filter_select;
        if ((int32_t)count <= 0) return 0xffffffff;
        for (i = 0; i < count; i++) {
            if (CALL(Selection_IsTaken, i) == 0) {
                if ((uint16_t)(cards[i] & 0xfff) == (uint16_t)param_2)
                    return i;
            }
        }
        goto filter_select;
    }
    if (id == 0x443) {
        k = (int32_t)count - 1;
        if (k >= 0) {
            do {
                if (CALL(Selection_IsTaken, (uint32_t)k) == 0) {
                    if ((uint16_t)(cards[k] & 0xfff) == Cpu_GraverobberPick)
                        return (uint32_t)k;
                }
                k--;
            } while (k >= 0);
        }
        goto table_scan;
    }
    if (id == 0x65 || id == 0x1ab) goto table_scan;
    if (id == 0x400) {
        i = 0;
        if ((int32_t)count > 0) {
            for (; i < count; i++) {
                if (CALL(Selection_IsTaken, i) == 0) {
                    bit = (cards[i] >> 12) & 1;
                    if (bit != (1u - param_1)) break;
                }
            }
        }
        count = i;
        if (i == 0) return 0xffffffff;
        goto filter_select;
    }
    goto filter_select;

table_scan:
    for (j = ADDR(Cpu_SelectionTable); j < ADDR(Cpu_GoodCards); j += 2) {
        for (i = 0; i < count; i++) {
            if (CALL(Selection_IsTaken, i) == 0) {
                cid = cards[i] & 0xfff;
                v1 = CALL(Card_Kind, cid) & 0xffff;
                if ((uint16_t)v1 == *(uint16_t *)j) return i;
            }
        }
    }
    goto filter_select;

min_select:
    best = -1;
    bestIdx = 0xffffffff;
    if ((int32_t)count > 0) {
        for (i = 0; i < count; i++) {
            if (CALL(Selection_IsTaken, i) != 0) continue;
            cid = cards[i] & 0xfff;
            v1 = CALL(Card_Defense, cid) & 0xffff;
            v2 = CALL(Card_Attack, cid) & 0xffff;
            if ((uint16_t)v2 > (uint16_t)v1)
                val = CALL(Card_Attack, cid) & 0xffff;
            else
                val = CALL(Card_Defense, cid) & 0xffff;
            if (best < 0 || (int32_t)val < best) {
                best = (int32_t)val;
                bestIdx = i;
            }
        }
    }
    return bestIdx;

filter_select:
    if ((int32_t)count <= 0) return 0xffffffff;
    bestVal = 0;
    cand = 0xffffffff;
    validCount = 0;
    maxOut2 = 0;
    id = CALL(Card_Kind, param_2) & 0xffff;
    if (id != 0x447 && id != 0x488) {
        maxOut1 = 0;
        for (j = 0; j < 5; j++) {
            CALL(Monster_CalcStats, 1u - param_1, j, (uint32_t)(uintptr_t)out);
            if (maxOut1 < out[1]) maxOut1 = out[1];
            if (maxOut2 < out[2]) maxOut2 = out[2];
        }
        for (j = 0; j < count; j++) {
            if (CALL(Selection_IsTaken, j) != 0) continue;
            cid = cards[j] & 0xfff;
            v1 = CALL(Card_Defense, cid) & 0xffff;
            v2 = CALL(Card_Attack, cid) & 0xffff;
            if ((uint16_t)v2 <= (uint16_t)v1)
                val = CALL(Card_Defense, cid) & 0xffff;
            else
                val = CALL(Card_Attack, cid) & 0xffff;
            if (bestVal >= val) continue;
            w = CALL(Card_Attack, cid) & 0xffff;
            if (maxOut1 <= (int32_t)w) {
                bestVal = val;
                cand = j;
                continue;
            }
            w = CALL(Card_Attack, cid) & 0xffff;
            if (maxOut2 < (int32_t)w) {
                bestVal = val;
                cand = j;
                continue;
            }
            w = CALL(Card_Defense, cid) & 0xffff;
            if (maxOut1 > (int32_t)w) continue;
            bestVal = val;
            cand = j;
        }
        if ((int32_t)cand >= 0) return cand;
    }

    best2 = 0;
    cand = 0xffffffff;
    validCount = 0;
    if ((int32_t)count > 0) {
        for (j = 0; j < count; j++) {
            if (CALL(Selection_IsTaken, j) != 0) continue;
            cid = cards[j] & 0xfff;
            v1 = CALL(Card_Attack, cid) & 0xffff;
            if ((int32_t)best2 < (int32_t)v1) {
                v2 = CALL(Card_Attack, cid) & 0xffff;
                best2 = v2;
                cand = j;
            }
            validCount++;
        }
        if ((int32_t)cand >= 0) return cand;
    }

    r = CALL(Rand_Range, (int32_t)validCount);
    i = 0;
    for (; i < count; i++) {
        if (CALL(Selection_IsTaken, i) == 0) {
            if (r == 0) return i;
            r--;
        }
    }
    return i;
}
