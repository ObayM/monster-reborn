#include "../decomp.h"

/* 1 if the attack was called off or has to pick another target */
GAME_FN(0x5a0f00, CDECLCALL, uint32_t, Battle_CheckTargets, (void)) {
    uint32_t side, idx, val, cnt, i, ebp = 0, team, idx2, esi;
    uint32_t cur = Battle_State & 0xffff;

    side = cur & 1;
    idx = (cur >> 8) & 7;
    val = *(uint32_t *)(ADDR(Place_Card) + side * 0xd44 + idx * 0x90);
    if ((uint32_t)Battle_AttackerSerial != ((val >> 12) & 1) + ((val >> 24) & 0x7f) * 2) {
        goto lab_f89;
    }
    if ((uint32_t)CALL(Monster_CanAttack, side, idx, 0) == 0) {
        uint32_t a = Battle_State << 0xf | 0x35;
        uint32_t b = (uint32_t)Battle_Places & 7;
        CALL(Event_Post, a, b, 1, 0);
    lab_f89:
        {
            uint8_t al = Duel_Phase;
            GAME_VAR(uint16_t, ADDR(Battle_State)) = GAME_VAR(uint16_t, ADDR(Battle_State)) & 0xfffb;
            Duel_PhaseStep = Duel_PhaseStep & 0xff00;
            GAME_VAR(uint16_t, ADDR(Duel_Phase)) = (uint16_t)(al | 0x100);
        }
        return 1;
    }

    cnt = 0;
    for (i = 0; (int32_t)i <= 4; i++) {
        uint32_t c = Battle_State & 0xffff;
        if (CALL(Monster_CanFight, c & 1, (c >> 8) & 7, (c >> 1) & 1, i) != 0) cnt++;
    }
    {
        uint32_t r = (uint32_t)CALL(Field_CountMonsters, (Battle_State >> 1) & 1);
        if (r != (GAME_VAR(uint32_t, ADDR(Battle_TargetCount)) & 0xff)) ebp = 1;
    }
    if (cnt != (uint32_t)Battle_PossibleTargets) ebp = 1;

    if (GAME_VAR(uint8_t, ADDR(Battle_State)) & 4) {
        int32_t r = (int32_t)CALL(Field_CountMonsters, (Battle_State >> 1) & 1);
        if (r > 0) {
            uint32_t c = Battle_State & 0xffff;
            if (CALL(Monster_CanHitPlayer, c & 1, (c >> 8) & 7) == 0) {
                c = Battle_State & 0xffff;
                if (CALL(Monster_AttacksDirectly, c & 1, (c >> 8) & 7) == 0) {
                    goto lab_17c;
                }
            }
        }
        goto lab_178;
    } else {
        uint32_t c;
        esi = Battle_State;
        c = esi & 0xffff;
        team = (c >> 1) & 1;
        idx2 = (c >> 0xb) & 7;
        val = *(uint32_t *)(ADDR(Place_Card) + team * 0xd44 + idx2 * 0x90);
        if ((val & 0xfff) == 0) goto lab_182;
        if ((Battle_TargetSerial & 0xffff) != ((val >> 12) & 1) + ((val >> 24) & 0x7f) * 2) goto lab_182;
        if (CALL(Place_CountAffecting, team, idx2, 0x422) != 0) goto lab_178;
        {
            uint32_t off = 0;
            uint32_t k = 0;
            do {
                uint32_t cc = Battle_State & 0xffff;
                if (k != ((cc >> 0xb) & 7)) {
                    uint32_t t = (cc >> 1) & 1;
                    if ((*(uint32_t *)(ADDR(Place_Card) + t * 0xd44 + off) & 0xfff) != 0) {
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
    esi = Battle_State;
lab_182:
    {
        uint8_t al = Duel_Phase;
        uint32_t e = (esi & 0xfffb) | 0x80;
        uint32_t c, d;
        Duel_PhaseStep = Duel_PhaseStep & 0xff00;
        GAME_VAR(uint16_t, ADDR(Battle_State)) = (uint16_t)e;
        d = (Battle_State >> 8) & 7;
        GAME_VAR(uint16_t, ADDR(Duel_Phase)) = (uint16_t)(al | 0x200);
        CALL(AttackDisplay_SetAttacker, d);
        c = Battle_State & 0xffff;
        CALL(Place_ChangeFlag, c & 1, (c >> 8) & 7, 0x11, 1);
    }
    return 1;
}
