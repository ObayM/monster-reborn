#include "../decomp.h"

/* checks a battle-side state against stored values; returns 0 when consistent, otherwise updates flags and returns 1 */
GAME_FN(0x5a0f00, CDECLCALL, uint32_t, sub_5a0f00, (void)) {
    uint32_t side, idx, val, cnt, i, ebp = 0, team, idx2, esi;
    uint32_t cur = GAME_VAR(uint32_t, 0xa57840) & 0xffff;

    side = cur & 1;
    idx = (cur >> 8) & 7;
    val = *(uint32_t *)(Place_Card + side * 0xd44 + idx * 0x90);
    if ((uint32_t)GAME_VAR(uint16_t, 0xa57986) != ((val >> 12) & 1) + ((val >> 24) & 0x7f) * 2) {
        goto lab_f89;
    }
    if ((uint32_t)CALL(Monster_CanAttack, side, idx, 0) == 0) {
        uint32_t a = GAME_VAR(uint32_t, 0xa57840) << 0xf | 0x35;
        uint32_t b = (uint32_t)GAME_VAR(uint8_t, 0xa57841) & 7;
        CALL(Event_Post_5b9170, a, b, 1, 0);
    lab_f89:
        {
            uint8_t al = GAME_VAR(uint8_t, 0xa577fa);
            GAME_VAR(uint16_t, 0xa57840) = GAME_VAR(uint16_t, 0xa57840) & 0xfffb;
            GAME_VAR(uint16_t, 0xa577fc) = GAME_VAR(uint16_t, 0xa577fc) & 0xff00;
            GAME_VAR(uint16_t, 0xa577fa) = (uint16_t)(al | 0x100);
        }
        return 1;
    }

    cnt = 0;
    for (i = 0; (int32_t)i <= 4; i++) {
        uint32_t c = GAME_VAR(uint32_t, 0xa57840) & 0xffff;
        if (CALL(Monster_CanFight, c & 1, (c >> 8) & 7, (c >> 1) & 1, i) != 0) cnt++;
    }
    {
        uint32_t r = (uint32_t)CALL(Field_CountMonsters, (GAME_VAR(uint32_t, 0xa57840) >> 1) & 1);
        if (r != (GAME_VAR(uint32_t, 0xa57984) & 0xff)) ebp = 1;
    }
    if (cnt != (uint32_t)GAME_VAR(uint8_t, 0xa57985)) ebp = 1;

    if (GAME_VAR(uint8_t, 0xa57840) & 4) {
        int32_t r = (int32_t)CALL(Field_CountMonsters, (GAME_VAR(uint32_t, 0xa57840) >> 1) & 1);
        if (r > 0) {
            uint32_t c = GAME_VAR(uint32_t, 0xa57840) & 0xffff;
            if (CALL(Monster_CanHitPlayer, c & 1, (c >> 8) & 7) == 0) {
                c = GAME_VAR(uint32_t, 0xa57840) & 0xffff;
                if (CALL(Monster_AttacksDirectly, c & 1, (c >> 8) & 7) == 0) {
                    goto lab_17c;
                }
            }
        }
        goto lab_178;
    } else {
        uint32_t c;
        esi = GAME_VAR(uint32_t, 0xa57840);
        c = esi & 0xffff;
        team = (c >> 1) & 1;
        idx2 = (c >> 0xb) & 7;
        val = *(uint32_t *)(Place_Card + team * 0xd44 + idx2 * 0x90);
        if ((val & 0xfff) == 0) goto lab_182;
        if ((GAME_VAR(uint32_t, 0xa57988) & 0xffff) != ((val >> 12) & 1) + ((val >> 24) & 0x7f) * 2) goto lab_182;
        if (CALL(Place_CountAffecting, team, idx2, 0x422) != 0) goto lab_178;
        {
            uint32_t off = 0;
            uint32_t k = 0;
            do {
                uint32_t cc = GAME_VAR(uint32_t, 0xa57840) & 0xffff;
                if (k != ((cc >> 0xb) & 7)) {
                    uint32_t t = (cc >> 1) & 1;
                    if ((*(uint32_t *)(Place_Card + t * 0xd44 + off) & 0xfff) != 0) {
                        if (CALL(Place_CountAffecting, t, k, 0x422) != 0) goto lab_17c;
                    }
                }
                off += 0x90;
                k++;
            } while ((int32_t)off < 0x2d0);
        }
    }
lab_178:
    if (ebp == 0) return 0;
lab_17c:
    esi = GAME_VAR(uint32_t, 0xa57840);
lab_182:
    {
        uint8_t al = GAME_VAR(uint8_t, 0xa577fa);
        uint32_t e = (esi & 0xfffb) | 0x80;
        uint32_t c, d;
        GAME_VAR(uint16_t, 0xa577fc) = GAME_VAR(uint16_t, 0xa577fc) & 0xff00;
        GAME_VAR(uint16_t, 0xa57840) = (uint16_t)e;
        d = (GAME_VAR(uint32_t, 0xa57840) >> 8) & 7;
        GAME_VAR(uint16_t, 0xa577fa) = (uint16_t)(al | 0x200);
        CALL(sub_413af0, d);
        c = GAME_VAR(uint32_t, 0xa57840) & 0xffff;
        CALL(Flags_CheckAndUpdate, c & 1, (c >> 8) & 7, 0x11, 1);
    }
    return 1;
}
