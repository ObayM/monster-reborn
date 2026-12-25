#include "../decomp.h"

/* picks the index of the best card slot to use for player `player`, or -1 */
GAME_FN(0x5b16c0, CDECLCALL, int32_t, sub_5b16c0, (uint32_t player)) {
    uint32_t esi = player;
    int32_t r;
    int32_t hasPrev = ((int32_t)CALL(sub_5ae9c0, esi, 0xffffffff, 1) != -1);
    uint32_t p, off, cnt, i;
    int32_t maxv, best, bestIdx;
    uint32_t edi, k;
    uint32_t ptr;

    if (!hasPrev && CALL(CountActiveSlots_56a000, esi) != 0) {
        edi = 1 - esi;
        if ((int32_t)CALL(CountActiveSlots_569d50, edi) > 0) {
            r = (int32_t)CALL(Player_FindCardById, esi, 0x1f4); if (r > -1) return r;
            r = (int32_t)CALL(Player_FindCardById, esi, 0x21c); if (r > -1) return r;
        }
        if ((int32_t)CALL(sub_56a8e0, esi, 0x16) > 0) {
            r = (int32_t)CALL(Player_FindCardById, esi, 0x1ab); if (r > -1) return r;
        }
        if ((int32_t)CALL(sub_56a8e0, esi, 0x15) > 0) {
            r = (int32_t)CALL(Player_FindCardById, esi, 0x65); if (r > -1) return r;
        }
        {
            uint32_t pp = esi & 1;
            uint32_t c = GAME_VAR(uint8_t, 0xa55d68 + pp * 0xd44);
            uint32_t qq = (0xffffffffu - esi) & 1;
            uint32_t o = GAME_VAR(uint8_t, 0xa55d68 + qq * 0xd44);
            if (c < 3 || (int32_t)o > (int32_t)(c + 2)) {
                r = (int32_t)CALL(Player_FindCardById, esi, 0x21b); if (r > -1) return r;
                r = (int32_t)CALL(Player_FindCardById, esi, 0x24e); if (r > -1) return r;
            }
        }
        if ((int32_t)CALL(sub_5699a0, edi, 0x15b) > 0) {
            r = (int32_t)CALL(Player_FindCardById, esi, 0x246); if (r > -1) return r;
        }
        if ((int32_t)CALL(sub_5699a0, edi, 0x148) > 0) {
            r = (int32_t)CALL(Player_FindCardById, esi, 0x27); if (r > -1) return r;
        }
        if ((int32_t)CALL(sub_56a320, edi, 0, 0, 1) > 1) {
            r = (int32_t)CALL(Player_FindCardById, esi, 0x109); if (r > -1) return r;
        }
        if ((int32_t)CALL(sub_56aa50, edi, 0) > 1) {
            r = (int32_t)CALL(Player_FindCardById, esi, 0x249); if (r > -1) return r;
        }
        if ((int32_t)CALL(sub_56aa50, edi, 0) > 0) {
            r = (int32_t)CALL(Player_FindCardById, esi, 0xdf); if (r > -1) return r;
        }
        if ((int32_t)CALL(sub_5afe90, esi) < 0) {
            r = (int32_t)CALL(Player_FindCardById, esi, 0x48b); if (r > -1) return r;
            r = (int32_t)CALL(Player_FindCardById, esi, 0x452); if (r > -1) return r;
        }
    }

    maxv = 0;
    for (k = 0; (int32_t)k < 5; k++) {
        int32_t v = (int32_t)CALL(sub_56f690, 1 - esi, k);
        if (maxv < v) maxv = v;
    }
    best = (int32_t)CALL(sub_5affd0, esi, esi, 0xffffffff, 1, 0);
    p = esi & 1;
    off = p * 0xd44;
    bestIdx = -1;
    cnt = GAME_VAR(uint8_t, 0xa55d68 + off);
    if ((uint16_t)cnt != 0) {
        ptr = 0xa56434 + off;
        i = 0;
        do {
            uint32_t id = GAME_VAR(uint16_t, ptr) & 0xfff;
            uint16_t a = (uint16_t)CALL(sub_402800, id);
            uint16_t b = (uint16_t)CALL(sub_4027b0, id);
            uint16_t m;
            int32_t v;
            if (b > a) m = (uint16_t)CALL(sub_4027b0, id);
            else m = (uint16_t)CALL(sub_402800, id);
            v = (int32_t)(uint32_t)m;
            if (CALL(Card_CheckPlayable_5aab90, esi, id) != 0) {
                uint32_t cid = CALL(Card_GetId, id);
                if (CALL(sub_5ae3e0, esi, 2, cid) == 0) {
                    int ok = 0;
                    if ((best < v && maxv <= v) ||
                        (hasPrev && (uint16_t)CALL(sub_4026c0, id) > 4)) {
                        if ((uint16_t)CALL(sub_4026c0, id) > 4 ||
                            CALL(CountActiveSlots_56a000, esi) != 0) {
                            if (CALL(sub_5aee70, esi, id, 0) != 0) ok = 1;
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
        } while ((int32_t)i < (int32_t)GAME_VAR(uint8_t, 0xa55d68 + off));
        if (bestIdx > -1) return bestIdx;
    }

    if (CALL(CountActiveSlots_56a000, esi) != 0) {
        uint32_t t = CALL(sub_5b3d30, esi);
        uint32_t lvl = (t != 0) ? 1 : 2;
        cnt = GAME_VAR(uint8_t, 0xa55d68 + off);
        if ((uint16_t)cnt != 0) {
            ptr = 0xa56434 + off;
            i = 0;
            do {
                uint32_t id = GAME_VAR(uint16_t, ptr) & 0xfff;
                if ((uint16_t)CALL(sub_4026c0, id) <= 4 &&
                    CALL(Card_CheckPlayable_5aab90, esi, id) != 0) {
                    uint32_t cid = CALL(Card_GetId, id);
                    if (CALL(sub_5ae3e0, esi, lvl, cid) == 0) return (int32_t)i;
                }
                ptr += 4;
                i++;
            } while ((int32_t)i < (int32_t)GAME_VAR(uint8_t, 0xa55d68 + off));
        }
    }
    return -1;
}
