#include "../decomp.h"

/* Scans the per-side card tables (5 wide + count-length list) for a matching card id and returns the first usable slot tag, or 0xffff */
GAME_FN(0x591a10, CDECLCALL, uint32_t, sub_591a10, (uint32_t param_1, uint32_t param_2, uint32_t param_3, uint32_t param_4)) {
    uint32_t ebp = (param_1 & 1) * 0xd44;
    uint16_t p2 = (uint16_t)param_2;
    uint16_t p3 = (uint16_t)param_3;
    uint16_t p4 = (uint16_t)param_4;
    uint8_t *tblA = (uint8_t *)Place_Card + ebp;
    uint8_t *tblB = (uint8_t *)Player_Hand + ebp;
    uint8_t *cntp = (uint8_t *)Player_HandCount + ebp;
    uint32_t i, entry, id, code, res;

    for (i = 0; i < 5; i++) {
        id = *(uint32_t *)(tblA + i * 0x90) & 0xfff;
        if (id == 0) continue;
        if (CALL(Monster_IgnoresSpells, param_1, i) != 0) continue;
        entry = *(uint32_t *)(tblA + i * 0x90);
        code = ((entry >> 12) & 1) + ((entry >> 24) & 0x7f) * 2;
        if (CALL(Card_IsProhibited, id, code) != 0) continue;
        if ((CALL(Card_Kind, id) & 0xffff) != p2 &&
            (CALL(Card_Kind, id) & 0xffff) != (uint32_t)(p2 + 2000)) continue;
        res = i + 0x4000;
        if ((uint16_t)res != p3 && (uint16_t)res != p4) return res;
    }

    if (*cntp != 0) {
        i = 0;
        do {
            entry = *(uint32_t *)(tblB + i * 4);
            id = entry & 0xfff;
            if (id != 0) {
                code = ((entry >> 12) & 1) + ((entry >> 24) & 0x7f) * 2;
                if (CALL(Card_IsProhibited, id, code) == 0) {
                    if ((CALL(Card_Kind, id) & 0xffff) == p2 ||
                        (CALL(Card_Kind, id) & 0xffff) == (uint32_t)(p2 + 2000)) {
                        res = i + 0x8000;
                        if ((uint16_t)res != p3 && (uint16_t)res != p4) return res;
                    }
                }
            }
            i++;
        } while (i < (uint32_t)*cntp);
    }

    for (i = 0; i < 5; i++) {
        id = *(uint32_t *)(tblA + i * 0x90) & 0xfff;
        if (id == 0) continue;
        if (CALL(Monster_IgnoresSpells, param_1, i) != 0) continue;
        entry = *(uint32_t *)(tblA + i * 0x90);
        code = ((entry >> 12) & 1) + ((entry >> 24) & 0x7f) * 2;
        if (CALL(Card_IsProhibited, id, code) != 0) continue;
        if (CALL(Card_IsSpecialId_568580, id) == 0) continue;
        res = i + 0x4000;
        if ((uint16_t)res != p3 && (uint16_t)res != p4) return res;
    }

    if (*cntp != 0) {
        i = 0;
        do {
            entry = *(uint32_t *)(tblB + i * 4);
            id = entry & 0xfff;
            if (id != 0) {
                code = ((entry >> 12) & 1) + ((entry >> 24) & 0x7f) * 2;
                if (CALL(Card_IsProhibited, id, code) == 0) {
                    if (CALL(Card_IsSpecialId_568580, id) != 0) {
                        res = i + 0x8000;
                        if ((uint16_t)res != p3 && (uint16_t)res != p4) return res;
                    }
                }
            }
            i++;
        } while (i < (uint32_t)*cntp);
    }

    return 0xffff;
}
