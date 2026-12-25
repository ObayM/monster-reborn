#include "../decomp.h"

static void Str_Release_403310(uint8_t *p) {
    uint8_t c = p[-1];
    if (c == 0 || c == 0xff) {
        CALL(Mem_Free, (uint32_t)(p - 1));
    } else {
        p[-1] = (uint8_t)(c - 1);
    }
}

/* picks a reaction/bust-up event for (param1, param2, param3) and dispatches it */
GAME_FN(0x403310, CDECLCALL, void, BustUp_OnCardResult, (uint32_t param1, int32_t param2, int32_t param3)) {
    uint32_t local_34 = 0;
    uint32_t ebx = 0;
    uint32_t bvar1 = 0;
    int32_t esi, edi;
    uint32_t obj1[4];
    uint32_t obj2[4];
    uint32_t obj3[4];

    if (param1 != (((uint8_t)~Duel_Seats) & 1)) {
        uint32_t idx = (uint32_t)(param3 - 1);
        if (idx <= 4) {
            switch (idx) {
            case 0:
            case 1: {
                uint32_t r = CALL(Card_FromKind, (uint32_t)param2);
                r = CALL(Card_Attack, r);
                if ((uint16_t)r >= 0x7d0) ebx = 1;
                local_34 = 0x10000054;
                break;
            }
            case 3:
                CALL(Sound_Play, 0x10000058, 0);
                break;
            case 4:
                ebx = 1;
                local_34 = 0x10000055;
                break;
            default:
                break;
            }
        }
        goto final;
    }

    esi = param2;
    edi = param3;

    if (esi > 0x2ef) {
        if (esi > 0x4cf) {
            if (esi == 0x52e) bvar1 = 1;
            goto L4035ae;
        }
        if (esi == 0x4cf) {
            local_34 = 0x10000062;
            goto L383;
        }
        if (esi == 0x2f8) {
            local_34 = 0x10000063;
            goto L383;
        }
        if (esi == 0x2f9) {
            bvar1 = 1;
            local_34 = 0x1000002e;
            goto L383;
        }
        goto L4035ae;
    }
    if (esi == 0x2ef) {
        bvar1 = 1;
        if (edi == 1 || edi == 2) local_34 = 0x10000065;
        else local_34 = 0x1000002f;
        goto L383;
    }
    if (esi > 0x51) {
        if (esi == 0x2e8) goto L4034ef;
        goto L4035ae;
    }
    if (esi == 0x51) goto L4034ef;
    if (esi == 0xf) {
        local_34 = 0x10000061;
        goto L383;
    }
    if (esi == 0x44) {
        ebx = 2;
        local_34 = 0x10000032;
        goto L383;
    }
    goto L4035ae;

L4034ef: {
        uint32_t p = CALL(Mem_Alloc, 0xa4);
        if (p == ebx) {
            CALL(DuelField_AddOverlay, 0);
            return;
        }
        p = CALL(BustUpSummon_Construct, p, (uint32_t)(esi == 0x2e8));
        CALL(DuelField_AddOverlay, p);
        return;
    }

L4035ae:
    if (edi == 3) {
        local_34 = 0x1000004d;
        goto final;
    }

L383:
    if (edi == 1 || edi == 2) {
        uint32_t r = CALL(Card_FromKind, (uint32_t)esi);
        r = CALL(Card_Attack, r);
        if ((uint16_t)r >= 0x73a) {
            uint32_t rr, len, i;
            const char *src = (const char *)STR(0x5eb564, "bust_up/reaction");
            uint32_t newp3;
            uint32_t a, b;

            rr = CALL(Random_Next, 0x5f25e8);
            ebx = 0xd;
            newp3 = (rr & 1) * 2 + 0x10000028;
            param3 = (int32_t)newp3;
            if (local_34 == 0) {
                local_34 = 0x1000002c + (uint32_t)(-(int32_t)(edi != 1));
            }
            if (bvar1) {
                ebx = 8;
                param3 = 0x10000029;
            }
            if (local_34 == 0x10000065) {
                param3 = 0x10000065;
                local_34 = 0;
            }
            CALL(Sound_Play, 0x2000000c, 0);
            ((uint8_t *)obj1)[0] = (uint8_t)param3;
            CALL(String_Tidy, (uint32_t)obj1, 0);

            len = 0;
            while (src[len] != 0) len++;
            if ((CALL(String_Reserve, (uint32_t)obj1, len, 1) & 0xff) != 0) {
                uint8_t *dst = (uint8_t *)obj1[1];
                for (i = 0; i < (len >> 2) * 4; i++) dst[i] = (uint8_t)src[i];
                for (; i < len; i++) dst[i] = (uint8_t)src[i];
                obj1[2] = len;
                ((uint8_t *)obj1[1])[len] = 0;
            }

            a = CALL(String_FromInt64, (uint32_t)obj3, ebx, (uint32_t)((int32_t)ebx >> 31), 2);
            b = CALL(String_ConcatCStr, (uint32_t)obj2, a, 0x5eb55c);
            CALL(String_AppendSub, (uint32_t)obj1, b, 0, String_NoPosition);

            if (obj2[1] != 0) Str_Release_403310((uint8_t *)obj2[1]);
            obj2[1] = 0;
            obj2[2] = 0;
            obj2[3] = 0;
            if (obj3[1] != 0) Str_Release_403310((uint8_t *)obj3[1]);

            {
                uint32_t p = CALL(Mem_Alloc, 0xbc);
                uint32_t res;
                if (p != 0) {
                    uint32_t name = obj1[1];
                    if (name == 0) name = ADDR(String_Empty);
                    res = CALL(BustUpReaction_ConstructTwoSounds, p, name, (uint32_t)param3, local_34, 1);
                } else {
                    res = 0;
                }
                CALL(DuelField_AddOverlay, res);
            }
            if (obj1[1] != 0) Str_Release_403310((uint8_t *)obj1[1]);
            return;
        }
    }

final:
    CALL(BustUp_Play, ebx, local_34);
}
