#include "../decomp.h"

GAME_FN(0x5b16c0, CDECLCALL, int32_t, Cpu_PickSummon, (uint32_t player)) {
    uint32_t esi = player;
    int32_t r;
    int32_t hasPrev = ((int32_t)CALL(Cpu_PickCheapTribute, esi, 0xffffffff, 1) != -1);
    uint32_t p, off, cnt, i;
    int32_t maxv, best, bestIdx;
    uint32_t edi, k;
    uint32_t ptr;

    if (!hasPrev && CALL(Field_CountFreeZones, esi) != 0) {
        edi = 1 - esi;
        if ((int32_t)CALL(Field_CountMonsters, edi) > 0) {
            r = (int32_t)CALL(Hand_FindKind, esi, 0x1f4); if (r > -1) return r;
            r = (int32_t)CALL(Hand_FindKind, esi, 0x21c); if (r > -1) return r;
        }
        if ((int32_t)CALL(Grave_CountType, esi, 0x16) > 0) {
            r = (int32_t)CALL(Hand_FindKind, esi, 0x1ab); if (r > -1) return r;
        }
        if ((int32_t)CALL(Grave_CountType, esi, 0x15) > 0) {
            r = (int32_t)CALL(Hand_FindKind, esi, 0x65); if (r > -1) return r;
        }
        {
            uint32_t pp = esi & 1;
            uint32_t c = GAME_VAR(uint8_t, ADDR(Player_HandCount) + pp * 0xd44);
            uint32_t qq = (0xffffffffu - esi) & 1;
            uint32_t o = GAME_VAR(uint8_t, ADDR(Player_HandCount) + qq * 0xd44);
            if (c < 3 || (int32_t)o > (int32_t)(c + 2)) {
                r = (int32_t)CALL(Hand_FindKind, esi, 0x21b); if (r > -1) return r;
                r = (int32_t)CALL(Hand_FindKind, esi, 0x24e); if (r > -1) return r;
            }
        }
        if ((int32_t)CALL(Field_CountActive, edi, 0x15b) > 0) {
            r = (int32_t)CALL(Hand_FindKind, esi, 0x246); if (r > -1) return r;
        }
        if ((int32_t)CALL(Field_CountActive, edi, 0x148) > 0) {
            r = (int32_t)CALL(Hand_FindKind, esi, 0x27); if (r > -1) return r;
        }
        if ((int32_t)CALL(Field_CountSpells, edi, 0, 0, 1) > 1) {
            r = (int32_t)CALL(Hand_FindKind, esi, 0x109); if (r > -1) return r;
        }
        if ((int32_t)CALL(Field_CountSetReady, edi, 0) > 1) {
            r = (int32_t)CALL(Hand_FindKind, esi, 0x249); if (r > -1) return r;
        }
        if ((int32_t)CALL(Field_CountSetReady, edi, 0) > 0) {
            r = (int32_t)CALL(Hand_FindKind, esi, 0xdf); if (r > -1) return r;
        }
        if ((int32_t)CALL(Cpu_CompareFields, esi) < 0) {
            r = (int32_t)CALL(Hand_FindKind, esi, 0x48b); if (r > -1) return r;
            r = (int32_t)CALL(Hand_FindKind, esi, 0x452); if (r > -1) return r;
        }
    }

    maxv = 0;
    for (k = 0; (int32_t)k < 5; k++) {
        int32_t v = (int32_t)CALL(Monster_Attack, 1 - esi, k);
        if (maxv < v) maxv = v;
    }
    best = (int32_t)CALL(Cpu_GetBestStat, esi, esi, 0xffffffff, 1, 0);
    p = esi & 1;
    off = p * 0xd44;
    bestIdx = -1;
    cnt = GAME_VAR(uint8_t, ADDR(Player_HandCount) + off);
    if ((uint16_t)cnt != 0) {
        ptr = ADDR(Player_Hand) + off;
        i = 0;
        do {
            uint32_t id = GAME_VAR(uint16_t, ptr) & 0xfff;
            uint16_t a = (uint16_t)CALL(Card_Defense, id);
            uint16_t b = (uint16_t)CALL(Card_Attack, id);
            uint16_t m;
            int32_t v;
            if (b > a) m = (uint16_t)CALL(Card_Attack, id);
            else m = (uint16_t)CALL(Card_Defense, id);
            v = (int32_t)(uint32_t)m;
            if (CALL(Summon_CheckNormal, esi, id) != 0) {
                uint32_t cid = CALL(Card_Kind, id);
                if (CALL(Cpu_ShouldKeep, esi, 2, cid) == 0) {
                    int ok = 0;
                    if ((best < v && maxv <= v) ||
                        (hasPrev && (uint16_t)CALL(Card_Level, id) > 4)) {
                        if ((uint16_t)CALL(Card_Level, id) > 4 ||
                            CALL(Field_CountFreeZones, esi) != 0) {
                            if (CALL(Cpu_HasTributesFor, esi, id, 0) != 0) ok = 1;
                        }
                    }
                    if (ok) {
                        bestIdx = (int32_t)i;
                        best = v;
                    }
                }
            }
            i++;
            ptr += 4;
        } while ((int32_t)i < (int32_t)GAME_VAR(uint8_t, ADDR(Player_HandCount) + off));
        if (bestIdx > -1) return bestIdx;
    }

    if (CALL(Field_CountFreeZones, esi) != 0) {
        uint32_t t = CALL(Cpu_WouldLoseNextTurn, esi);
        uint32_t lvl = (t != 0) ? 1 : 2;
        cnt = GAME_VAR(uint8_t, ADDR(Player_HandCount) + off);
        if ((uint16_t)cnt != 0) {
            ptr = ADDR(Player_Hand) + off;
            i = 0;
            do {
                uint32_t id = GAME_VAR(uint16_t, ptr) & 0xfff;
                if ((uint16_t)CALL(Card_Level, id) <= 4 &&
                    CALL(Summon_CheckNormal, esi, id) != 0) {
                    uint32_t cid = CALL(Card_Kind, id);
                    if (CALL(Cpu_ShouldKeep, esi, lvl, cid) == 0) return (int32_t)i;
                }
                ptr += 4;
                i++;
            } while ((int32_t)i < (int32_t)GAME_VAR(uint8_t, ADDR(Player_HandCount) + off));
        }
    }
    return -1;
}
