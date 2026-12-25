#include "../decomp.h"

/* everything it can answer an attack with */
GAME_FN(0x5b2640, CDECLCALL, uint32_t, Cpu_WantsAttackTrap, (uint8_t *p)) {
    uint16_t w1 = *(uint16_t *)(p + 2);
    if ((w1 & 0xfc0) != 0x480) return 0;

    uint32_t uVar8 = w1 & 1;
    uint32_t v = Battle_State & 0xffff;
    uint32_t uVar9 = v & 1;
    uint32_t uVar7 = (v >> 8) & 7;
    uint32_t uVar3 = (v >> 1) & 1;
    uint32_t uStack_4 = (v >> 11) & 7;
    int bVar1 = (uStack_4 >= 5);

    uint32_t puVar4 = CALL(Monster_Attack, uVar9, uVar7);
    uint32_t iStack_8;
    if (bVar1) {
        iStack_8 = 0;
    } else {
        uint32_t idx = uVar3 * 0xd44 + uStack_4 * 0x90;
        if (*(uint8_t *)((uint8_t *)ADDR(Place_Flags) + idx) & 1)
            iStack_8 = CALL(Monster_Defense, uVar3, uStack_4);
        else
            iStack_8 = CALL(Monster_Attack, uVar3, uStack_4);
    }

    uint32_t id = CALL(Card_Kind, *(uint16_t *)p) & 0xffff;

    if ((int32_t)id > 0x44a) goto L_gt44a;
    if (id == 0x44a) {
        if (CALL(Cpu_CheckRapidFireMagician, uVar8) == 0) return 0;
        goto L_15c;
    }
    if ((int32_t)id > 0x3c0) goto L_gt3c0;
    if (id == 0x3c0) goto L_3c0;
    if ((int32_t)id > 0x2ad) goto L_gt2ad;
    if (id == 0x2ad) goto L_2ad;
    if (id == 0x15c) goto L_15c;
    if (id != 0x28a) return 0;

    if (uVar9 != 1 - uVar8) return 0;
    if (bVar1) return 0;
    if ((int32_t)puVar4 < (int32_t)iStack_8) return 0;
    if (CALL(Field_CountMonstersIf, uVar8, 1, 0) == 0) return 0;
    return 1;

L_gt2ad:
    if (id != 0x3b1) return 0;
    {
        if (uVar9 != 1 - uVar8) return 0;
        if (bVar1) return 0;
        uint32_t idx = uVar3 * 0xd44 + uStack_4 * 0x90;
        uint32_t card = *(uint32_t *)((uint8_t *)ADDR(Place_Card) + idx) & 0xfff;
        uint32_t r = CALL(Card_HasFlipEffect, card, 0xffffffff);
        if (r != 0) {
            return (uint32_t)((*(uint8_t *)((uint8_t *)ADDR(Place_Flags) + idx) >> 1) & 1);
        }
        if ((int32_t)puVar4 < (int32_t)iStack_8) return 0;
        if ((int32_t)iStack_8 < 0x708) return 0;
        return 1;
    }

L_3c0:
    if (uVar9 != 1 - uVar8) return 0;
    if (bVar1) {
        uint16_t th = *(uint16_t *)((uint8_t *)ADDR(Player_LifePoints) + uVar8 * 0xd44);
        if ((int32_t)puVar4 < (int32_t)th) {
            if ((int32_t)puVar4 < 0x5dc) return 0;
            return 1;
        }
        return 1;
    } else {
        if ((int32_t)puVar4 < (int32_t)iStack_8) {
            if ((int32_t)puVar4 < 0x5dc) return 0;
            return 1;
        }
        return 1;
    }

L_gt3c0:
    if (id - 0x3de > 0x69) return 0;
    if (id == 0x3de) goto L_2ad;
    if (id == 0x41f || id == 0x420) goto L_41f;
    if (id == 0x447) goto L_447;
    return 0;

L_gt44a:
    if ((int32_t)id > 0x52b) {
        if (id == 0x590) goto L_41f;
        if (id == 0x5f9) goto L_5f9;
        if (id == 0x76e) goto L_447;
        return 0;
    }
    if (id == 0x52b) goto L_52b;
    if (id - 0x44b > 0xda) return 0;
    if (id == 0x44b) goto L_41f;
    if (id == 0x4be) goto L_4be;
    if (id == 0x4dd) goto L_447;
    if (id == 0x525) goto L_525;
    return 0;

L_2ad:
    return (uVar9 == (1 - ((*(uint8_t *)(p + 2)) & 1))) ? 1 : 0;

L_15c:
    {
        uint32_t opp = 1 - uVar8;
        if (uVar9 != opp) return 0;
        if (CALL(Field_CountActive, uVar8, 0x15c) != 0) return 1;
        if (bVar1) {
            uint16_t th = *(uint16_t *)((uint8_t *)ADDR(Player_LifePoints) + uVar8 * 0xd44);
            if ((int32_t)puVar4 < (int32_t)th) return 0;
            return 1;
        } else {
            uint32_t attack = (uint32_t)p, place = uStack_4;
            CALL(Field_GetBestStats, opp, &attack, &place, 1);
            if (puVar4 != attack) return 0;
            return 1;
        }
    }

L_41f:
    if (uVar9 != 1 - uVar8) return 0;
    if (bVar1) {
        uint16_t th = *(uint16_t *)((uint8_t *)ADDR(Player_LifePoints) + uVar8 * 0xd44);
        if ((int32_t)puVar4 >= (int32_t)th) return 1;
        if ((int32_t)puVar4 >= 0x5dc) return 1;
        CALL(Field_CountMonstersIf, 1 - uVar8, 1, 1);
        return 1;
    } else {
        if ((int32_t)puVar4 >= (int32_t)iStack_8) return 1;
        if (CALL(Cpu_WouldLoseNextTurn, uVar8) != 0) return 1;
        return 0;
    }

L_447:
    if (uVar9 != 1 - uVar8) return 0;
    if (!bVar1) return 0;
    if (CALL(Field_CountMonsters, (*(uint8_t *)(p + 2)) & 1) != 0) return 0;
    return 1;

L_52b:
    if (uVar9 != 1 - uVar8) return 0;
    {
        uint32_t idx = uVar7 * 0x90 + uVar9 * 0xd44;
        uint16_t card = *(uint16_t *)((uint8_t *)ADDR(Place_Card) + idx);
        card &= 0xfff;
        uint32_t r = CALL(Card_Level, card);
        return ((uint16_t)r >= 4) ? 1 : 0;
    }

L_4be:
    if (uVar9 == 1 - uVar8) {
        uint16_t th = *(uint16_t *)((uint8_t *)ADDR(Player_LifePoints) + (1 - uVar8) * 0xd44);
        if ((int32_t)puVar4 >= (int32_t)th) return 1;
        if ((int32_t)puVar4 > 0x5db) return 1;
        if (bVar1) {
            uint16_t th2 = *(uint16_t *)((uint8_t *)ADDR(Player_LifePoints) + uVar8 * 0xd44);
            if ((int32_t)puVar4 >= (int32_t)th2) return 1;
        } else {
            if ((int32_t)puVar4 >= (int32_t)iStack_8) return 1;
        }
    }
    return 0;

L_525:
    if (uVar9 == 1 - uVar8 && !bVar1 && (int32_t)puVar4 >= (int32_t)iStack_8) {
        uint32_t off = 0;
        uint32_t i = 0;
        do {
            if (i != uStack_4) {
                uint32_t idx = off + uVar8 * 0xd44;
                if ((*(uint32_t *)((uint8_t *)ADDR(Place_Card) + idx) & 0xfff) != 0 &&
                    (*(uint8_t *)((uint8_t *)ADDR(Place_Flags) + idx) & 1) == 0) {
                    uint32_t val = CALL(Monster_Attack, uVar8, i);
                    if ((int32_t)puVar4 < (int32_t)val) return 1;
                }
            }
            off += 0x90;
            i++;
        } while (off < 0x2d0);
    }
    return 0;

L_5f9:
    {
        uint32_t opp = 1 - uVar8;
        *(uint32_t *)((uint8_t *)guest_frame() + 0x24) = opp;
        if (uVar9 != opp) return 0;
        if (bVar1) return 0;
        if ((int32_t)puVar4 < (int32_t)iStack_8) return 0;
        uint32_t off = 0;
        uint32_t i = 0;
        do {
            if (i != uVar7) {
                uint32_t idx = off + opp * 0xd44;
                if ((*(uint32_t *)((uint8_t *)ADDR(Place_Card) + idx) & 0xfff) != 0 &&
                    (*(uint8_t *)((uint8_t *)ADDR(Place_Flags) + idx) & 2) != 0) {
                    uint32_t val = CALL(Monster_Attack, opp, i);
                    if ((int32_t)val < (int32_t)iStack_8) return 1;
                }
            }
            off += 0x90;
            i++;
        } while (off < 0x2d0);
        return 0;
    }
}
