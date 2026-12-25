#include "../decomp.h"

/* monster effects and flips */
GAME_FN(0x5b6690, CDECLCALL, uint32_t, Cpu_UseMonsters, (uint32_t p)) {
    uint32_t a;
    uint32_t i;
    uint32_t off;
    uint16_t *ptr;

    for (a = ADDR(Cpu_MonsterEffects); (int32_t)a < ADDR(Cpu_PlayLast); a += 8) {
        if (CALL(Cpu_TryPlay, p, a) != 0) {
            return 1;
        }
    }
    off = (p & 1) * 0xd44;
    ptr = (uint16_t *)(ADDR(Place_Flags) + off);
    i = 0;
    for (;;) {
        uint32_t cid = (*(uint32_t *)((uint8_t *)ptr - 6)) & 0xfff;
        if (CALL(Monster_CanChangePosition, p, i) != 0) {
            if (((*ptr & 2) == 0) && CALL(Player_CanNormalSummon, p) != 0) {
                uint32_t b = 0;
                uint32_t id = CALL(Card_Kind, cid) & 0xffff;
                int mode = 0; /* 0 none, 1 =67f5, 2 =6813, 3 =6843, 4 =6961 */
                if (id <= 0x259) {
                    if (id == 0x259) mode = 1;
                    else if (id > 0x21c) {
                        if (id == 0x231) mode = 4;
                        else if (id == 0x249) mode = 3;
                        else if (id == 0x24e) {
                            b = (*(uint8_t *)(ADDR(Player_HandCount) + off) < 5);
                        }
                    } else if (id == 0x21c) mode = 1;
                    else if (id == 0x53 || id == 0xdf) {
                        uint32_t o = 1 - p;
                        int32_t x = (int32_t)CALL(Field_CountSetReady, o, 0);
                        int32_t y = (int32_t)CALL(Field_CountFaceUpSpells, o);
                        b = ((int32_t)(x + y) > 0);
                    } else if (id == 0x1f4) mode = 1;
                } else if (id <= 0x48b) {
                    if (id == 0x48b) mode = 2;
                    else if (id == 0x280) mode = 1;
                    else if (id == 0x2fa) mode = 4;
                    else if (id == 0x452) mode = 2;
                } else if (id == 0x4e7) {
                    b = ((int32_t)CALL(Field_CountRace, 1 - p, 7) > 0);
                } else if (id == 0x53a) {
                    uint32_t *q = (uint32_t *)(ADDR(Place_Card) + (((uint32_t)-1 - p) & 1) * 0xd44);
                    int n;
                    for (n = 5; n != 0; n--) {
                        if (((*q & 0xfff) != 0) && ((*((uint8_t *)q + 6) & 2) != 0)) {
                            uint32_t r = CALL(Card_Level, (uint32_t)(*(uint16_t *)q & 0xfff));
                            if ((uint16_t)r == 4) b = 1;
                        }
                        q = (uint32_t *)((uint8_t *)q + 0x90);
                    }
                } else if (id == 0x5f1) mode = 3;

                if (mode == 1) {
                    b = ((int32_t)CALL(Field_CountMonsters, 1 - p) > 0);
                } else if (mode == 2) {
                    b = ((int32_t)CALL(Cpu_CompareFields, p) < 0);
                } else if (mode == 3) {
                    b = ((int32_t)CALL(Field_CountSpells, 1 - p, 0, 0, 1) > 1);
                } else if (mode == 4) {
                    b = 1;
                }
                if (b) {
                    CALL(Summon_Flip, p, i);
                    return 1;
                }
            }
            {
                uint16_t f = *ptr;
                if ((f & 2) && (f & 1)) {
                    uint32_t r = CALL(Card_Kind, cid);
                    if ((uint16_t)r == 0x5e && CALL(Field_CountMonsters, 1 - p) != 0) {
                        CALL(Monster_SwitchPosition, p, i, 0, 0, 1);
                        return 1;
                    }
                }
            }
            {
                uint16_t f = *ptr;
                if ((f & 2) && !(f & 1)) {
                    uint32_t r = CALL(Card_Kind, cid);
                    if ((uint16_t)r == 0x77 && CALL(Field_CountMonsters, 1 - p) != 0) {
                        CALL(Monster_SwitchPosition, p, i, 0, 0, 1);
                        return 1;
                    }
                }
            }
        }
        ptr = (uint16_t *)((uint8_t *)ptr + 0x90);
        i++;
        if ((int32_t)i > 4) return 0;
    }
}
