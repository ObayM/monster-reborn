#include "../decomp.h"

GAME_FN(0x5b3fa0, CDECLCALL, uint32_t, Cpu_AskTarget, (uint8_t *s, uint32_t param_2, int32_t param_3))
{
    uint32_t eax, ebx, ecx, edx, edi, ebp;
    uint32_t bit, player, card;
    int32_t v;
    struct { int32_t f0, f1, f2; } out;

    (void)param_2;

    *(uint16_t *)(s + 4) &= 0x1fff;
    if (CALL(Effect_CountTargets, (uint32_t)s) == 0)
        return 1;

    if (param_3 > 0x3f7) goto L460e;
    if (param_3 == 0x3f7) goto L441c;
    if (param_3 > 0x1d4) goto L435a;
    if (param_3 == 0x1d4) goto L415d;
    if (param_3 == 0x5e) goto L40e0;
    if (param_3 != 0x12c) goto L4316;

    /* param_3 == 0x12c */
    bit = *(uint8_t *)(s + 2) & 1;
    edi = bit;
    eax = CALL(Card_Kind, (uint32_t)*(uint16_t *)s);
    eax &= 0xffff;
    if (eax > 0x4ea) goto L407a;
    if (eax >= 0x4e9) goto L4088;
    if (eax == 0x290) goto L403a;
    if (eax <= 0x415) goto L4095;
    if (eax <= 0x417) goto L4088;
    goto L4095;

L403a:
    ecx = *(uint8_t *)(s + 2) & 1;
    if (*(uint16_t *)((uint8_t *)ADDR(Player_LifePoints) + ecx * 0xd44u)
        <= *(uint16_t *)((uint8_t *)ADDR(Player_LifePoints) + (1 - ecx) * 0xd44u))
        goto L4095;
    goto L408e;

L407a:
    if (eax == 0x58b) goto L4088;
    if (eax != 0x60c) goto L4095;
    goto L4088;

L4088:
    ecx = *(uint8_t *)(s + 2) & 1;
L408e:
    edi = 1 - ecx;

L4095:
    v = (int32_t)CALL(Cpu_PickEquipTarget, (uint32_t)s, edi, 0xffffffff, 1);
    if (v >= 0) {
        CALL(Effect_AddTarget, (uint32_t)s, edi, (uint32_t)v);
        return 1;
    }
    ebx = 1 - edi;
    v = (int32_t)CALL(Cpu_PickEquipTarget, (uint32_t)s, ebx, 0xffffffff, 1);
    if (v < 0) goto L4316;
    CALL(Effect_AddTarget, (uint32_t)s, ebx, (uint32_t)v);
    return 1;

L40e0:
    eax = CALL(Card_Kind, (uint32_t)*(uint16_t *)s);
    if ((uint16_t)eax == 0x15c) {
        bit = *(uint8_t *)(s + 2) & 1;
        if (bit == *(uint8_t *)(s + 0x10))
            v = (int32_t)*(uint8_t *)(s + 0x13);
        else
            v = (int32_t)*(uint8_t *)(s + 0x11);
    } else {
        bit = *(uint8_t *)(s + 2) & 1;
        v = (int32_t)CALL(Cpu_PickTarget, (uint32_t)s, 1 - bit, 1, 0, 0xffffffff);
    }
    if (v > -1) {
        bit = *(uint8_t *)(s + 2) & 1;
        CALL(Effect_AddTarget, (uint32_t)s, 1 - bit, (uint32_t)v);
        return 1;
    }
    goto L4316;

L415d:
    ebp = 5;
    edi = 0x2d0;
    ebx = 0xfff;
L416c:
    bit = *(uint8_t *)(s + 2) & 1;
    player = 1 - bit;
    {
        uint8_t *ent = (uint8_t *)ADDR(Place_Card) + player * 0xd44u + edi;
        if ((*(uint32_t *)ent & 0xfff) == 0) goto L41da;
        if ((*(uint8_t *)(ent + 0x8c) & 2) == 0) goto L41da;
        card = (uint32_t)(*(uint16_t *)ent) & 0xfff;
        eax = CALL(Card_SpellIcon, card);
        eax &= 0xffff;
        if ((int32_t)eax < 2) goto L41da;
        if ((int32_t)eax > 4) goto L41da;
        bit = *(uint8_t *)(s + 2) & 1;
        if (CALL(Effect_IsTarget, (uint32_t)s, 1 - bit, ebp) != 0)
            goto L424e;
    }
L41da:
    edi += 0x90;
    ebp++;
    if (edi <= 0x5a0) goto L416c;
    goto L41e9;

L41e9:
    ebp = 5;
    edi = 0x2d0;
L41f3:
    bit = *(uint8_t *)(s + 2) & 1;
    player = 1 - bit;
    {
        uint8_t *ent = (uint8_t *)ADDR(Place_Card) + player * 0xd44u + edi;
        if ((*(uint32_t *)ent & 0xfff) == 0) goto L423d;
        if ((*(uint8_t *)(ent + 6) & 2) == 0) goto L423d;
        if ((*(uint8_t *)(ent + 0x8c) & 2) != 0) goto L423d;
        if (CALL(Effect_IsTarget, (uint32_t)s, player, ebp) != 0)
            goto L4273;
    }
L423d:
    edi += 0x90;
    ebp++;
    if (edi <= 0x5a0) goto L41f3;
    goto L4298;

L424e:
    bit = *(uint8_t *)(s + 2) & 1;
    CALL(Effect_AddTarget, (uint32_t)s, 1 - bit, ebp);
    return 1;

L4273:
    bit = *(uint8_t *)(s + 2) & 1;
    CALL(Effect_AddTarget, (uint32_t)s, 1 - bit, ebp);
    return 1;

L4298:
    ebp = 5;
    edi = 0x2d0;
L42a2:
    bit = *(uint8_t *)(s + 2) & 1;
    player = 1 - bit;
    {
        uint8_t *ent = (uint8_t *)ADDR(Place_Card) + player * 0xd44u + edi;
        eax = *(uint32_t *)ent & 0xfff;
        if (eax == 0) goto L4307;
        if ((*(uint8_t *)(ent + 6) & 2) != 0) goto L4307;
        if ((*(uint8_t *)(ent + 7) & 4) != 0) {
            if ((int32_t)CALL(Card_SpellSpeed, eax) >= 2) goto L4307;
        }
        bit = *(uint8_t *)(s + 2) & 1;
        if (CALL(Effect_IsTarget, (uint32_t)s, 1 - bit, ebp) != 0)
            goto L4335;
    }
L4307:
    edi += 0x90;
    ebp++;
    if (edi <= 0x5a0) goto L42a2;
    goto L4316;

L4335:
    bit = *(uint8_t *)(s + 2) & 1;
    CALL(Effect_AddTarget, (uint32_t)s, 1 - bit, ebp);
    return 1;

L435a:
    if (param_3 == 0x1f4) goto L43c2;
    if (param_3 != 0x3ab) goto L4316;

    bit = *(uint8_t *)(s + 2) & 1;
    edi = 1 - bit;
    v = (int32_t)CALL(Cpu_PickTarget, (uint32_t)s, edi, 1, 0, 0xffffffff);
    if (v < 0) {
        edi = 1 - edi;
        v = (int32_t)CALL(Cpu_PickTarget, (uint32_t)s, edi, 1, 0, 0xffffffff);
        if (v < 0) goto L4316;
    }
    CALL(Effect_AddTarget, (uint32_t)s, edi, (uint32_t)v);
    return 1;

L43c2:
    bit = *(uint8_t *)(s + 2) & 1;
    edi = 1 - bit;
    v = (int32_t)CALL(Cpu_PickTarget, (uint32_t)s, edi, 1, 1, 0xffffffff);
    if (v < 0) {
        edi = 1 - edi;
        v = (int32_t)CALL(Cpu_PickTarget, (uint32_t)s, edi, 0xffffffff, 0xffffffff, 0xffffffff);
        if (v < 0) goto L4316;
    }
    CALL(Effect_AddTarget, (uint32_t)s, edi, (uint32_t)v);
    return 1;

L441c:
    eax = CALL(Card_Kind, (uint32_t)*(uint16_t *)s) & 0xffff;
    if (eax > 0x434) goto L44d9;
    if (eax == 0x434) goto L4456;
    if (eax == 0x3f7) goto L44ef;
    if (eax == 0x3f8) goto L4456;
    if (eax == 0x433) goto L44ef;
    goto L4316;

L44d9:
    if (eax == 0x43a) goto L4582;
    if (eax != 0x5fe) goto L4316;
    goto L44ef;

L44ef:
    bit = *(uint8_t *)(s + 2) & 1;
    if (*(uint8_t *)(s + 0x10) == bit)
        edi = *(uint8_t *)(s + 0x11);
    else
        edi = *(uint8_t *)(s + 0x13);
    if ((*(uint8_t *)((uint8_t *)ADDR(Place_Flags) + bit * 0xd44u + edi * 0x90u) & 1) != 0)
        goto L456a;
    if (CALL(Effect_IsTarget, (uint32_t)s, bit, edi) == 0)
        goto L456a;
    CALL(Effect_AddTarget, (uint32_t)s, s[2] & 1u, edi);
    return 1;

L4456:
    bit = *(uint8_t *)(s + 2) & 1;
    if (*(uint8_t *)(s + 0x10) == bit)
        edi = *(uint8_t *)(s + 0x11);
    else
        edi = *(uint8_t *)(s + 0x13);
    if ((*(uint8_t *)((uint8_t *)ADDR(Place_Flags) + bit * 0xd44u + edi * 0x90u) & 1) == 0)
        goto L456a;
    if (CALL(Effect_IsTarget, (uint32_t)s, bit, edi) == 0)
        goto L456a;
    CALL(Effect_AddTarget, (uint32_t)s, s[2] & 1u, edi);
    return 1;

L456a:
    bit = *(uint8_t *)(s + 2) & 1;
    eax = CALL(Cpu_PickRandomTarget, (uint32_t)s, bit);
    return eax;

L4582:
    bit = *(uint8_t *)(s + 2) & 1;
    player = 1 - bit;
    if (*(uint8_t *)(s + 0x10) == player)
        edi = *(uint8_t *)(s + 0x11);
    else
        edi = *(uint8_t *)(s + 0x13);
    if ((*(uint8_t *)((uint8_t *)ADDR(Place_Flags) + player * 0xd44u + edi * 0x90u) & 1) == 0)
        goto L4316;
    if (CALL(Effect_IsTarget, (uint32_t)s, player, edi) == 0)
        goto L4316;
    CALL(Effect_AddTarget, (uint32_t)s, 1 - (s[2] & 1u), edi);
    return 1;

L460e:
    if (param_3 > 0x4de) goto L480a;
    if (param_3 == 0x4de) goto L4742;
    if (param_3 == 0x413) goto L4647;
    if (param_3 != 0x430) goto L4316;
    bit = *(uint8_t *)(s + 2) & 1;
    eax = CALL(Cpu_PickRandomTarget, (uint32_t)s, bit);
    return eax;

L4647:
    ebp = 0;
    ebx = 0;
    edi = 0;
L464d:
    bit = *(uint8_t *)(s + 2) & 1;
    {
        uint8_t *ent = (uint8_t *)ADDR(Place_Card) + bit * 0xd44u + edi;
        if ((*(uint32_t *)ent & 0xfff) != 0 && (*(uint8_t *)(ent + 6) & 1) == 0) {
            eax = CALL(Monster_Attack, bit, ebx);
            if ((int32_t)ebp <= (int32_t)eax) {
                bit = *(uint8_t *)(s + 2) & 1;
                eax = CALL(Monster_Attack, bit, ebx);
                ebp = eax;
            }
        }
    }
    edi += 0x90;
    ebx++;
    if (edi < 0x2d0) goto L464d;

    if (ebp == 0) {
        bit = *(uint8_t *)(s + 2) & 1;
        ebp = CALL(Cpu_GetBestStat, bit, bit, 0xffffffff, 1, 0);
    }
    *(uint16_t *)(s + 4) &= 0x1fff;
    edi = 0;
L46cc:
    bit = *(uint8_t *)(s + 2) & 1;
    if (CALL(Effect_IsTarget, (uint32_t)s, 1 - bit, edi) != 0) {
        bit = *(uint8_t *)(s + 2) & 1;
        CALL(Monster_CalcStats, 1 - bit, edi, (uint32_t)&out);
        if ((int32_t)out.f1 >= (int32_t)ebp && out.f2 < (int32_t)ebp) {
            bit = *(uint8_t *)(s + 2) & 1;
            CALL(Effect_AddTarget, (uint32_t)s, 1 - bit, edi);
            return 1;
        }
    }
    edi++;
    if (edi < 5) goto L46cc;
    goto L4316;

L4742:
    ebx = 0xffffffff;
    ebp = 0;
    {
        uint32_t i = 0;
        int32_t bestIdx = -1;
        for (;;) {
            bit = *(uint8_t *)(s + 2) & 1;
            player = 1 - bit;
            edi = *(uint32_t *)((uint8_t *)ADDR(Place_Card) + player * 0xd44u + ebp) & 0xfff;
            if (edi != 0) {
                if (CALL(Effect_IsTarget, (uint32_t)s, player, i) != 0) {
                    eax = CALL(Card_Attack, edi) & 0xffff;
                    if ((int32_t)eax > (int32_t)ebx) {
                        eax = CALL(Card_Attack, edi);
                        ebx = eax & 0xffff;
                        bestIdx = (int32_t)i;
                    }
                }
            }
            ebp += 0x90;
            i++;
            if (ebp <= 0x240) continue;
            break;
        }
        if (bestIdx <= -1) goto L4316;
        bit = *(uint8_t *)(s + 2) & 1;
        CALL(Effect_AddTarget, (uint32_t)s, 1 - bit, (uint32_t)bestIdx);
        return 1;
    }

L480a:
    if (param_3 != 0x5f9) goto L4316;
    bit = *(uint8_t *)(s + 2) & 1;
    edi = 1 - bit;
    v = (int32_t)CALL(Cpu_PickTarget, (uint32_t)s, edi, 0xffffffff, 1, 0xffffffff);
    if (v < 0) goto L4316;
    bit = *(uint8_t *)(s + 2) & 1;
    CALL(Effect_AddTarget, (uint32_t)s, 1 - bit, (uint32_t)v);
    return 1;

L4316:
    bit = *(uint8_t *)(s + 2) & 1;
    eax = CALL(Cpu_PickRandomTarget, (uint32_t)s, 1 - bit);
    return eax;
}
