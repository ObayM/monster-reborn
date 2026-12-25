#include "../decomp.h"

/* State-machine tick: reads routing state, advances step counters, and manages a shared-ref entry */
typedef struct LocalSharedRef {
    uint32_t vtbl; /* 0x00 */
    uint32_t obj;  /* 0x04 */
    uint32_t next; /* 0x08 */
    uint32_t prev; /* 0x0c */
} LocalSharedRef;

GAME_FN(0x4067d0, CDECLCALL, void, sub_4067d0, (void)) {
    uint8_t *F = (uint8_t *)guest_frame();
    uint32_t *slot_2c = (uint32_t *)(F + 0x10);
    uint32_t *slot_28 = (uint32_t *)(F + 0x14);
    uint32_t *slot_24 = (uint32_t *)(F + 0x18);
    uint32_t *slot_20 = (uint32_t *)(F + 0x1c);
    uint32_t *slot_1c = (uint32_t *)(F + 0x20);
    uint32_t *slot_18 = (uint32_t *)(F + 0x24);
    uint32_t *slot_14 = (uint32_t *)(F + 0x28);
    uint8_t *ref = F + 0x2c;

    uint16_t w2 = GAME_VAR(uint16_t, Event_Arg1);
    uint32_t d0 = GAME_VAR(uint32_t, Event_Current);
    uint16_t w6 = GAME_VAR(uint16_t, Event_Arg3);
    uint32_t d4raw = GAME_VAR(uint32_t, Event_Arg2);

    uint8_t b2 = (uint8_t)w2;
    uint8_t b3 = (uint8_t)(w2 >> 8);
    *slot_28 = (uint32_t)(b2 >> 4);
    *slot_2c = (uint32_t)(b2 & 0x0f);
    *slot_14 = (uint32_t)(b3 >> 4);
    *slot_1c = ((uint32_t)b3 >> 1) & 1u;
    *slot_20 = (uint32_t)b3 & 1u;
    uint32_t uVar10 = (d0 >> 15) & 1u;
    *slot_24 = uVar10;

    uint32_t key = ((uint32_t)w6 << 16) | (d4raw & 0xffffu);
    *slot_18 = key;

    uint32_t card = CALL(Card_FromKind, key & 0xfffu);
    *slot_18 = (key & 0xfffff000u) | (card & 0xfffu);
    uint32_t uVar3 = *slot_18 & 0xfffu;

    uint32_t t = CALL(Duel_GetVersion);
    uint32_t uVar6, uVar8;
    if ((int32_t)t < 1000) {
        if (*slot_2c == 0x0e) {
            uVar8 = *slot_28;
            uVar6 = 1;
        } else {
            uVar6 = *slot_28;
            uVar8 = *slot_24;
        }
    } else {
        if (*slot_2c == 0x0d || *slot_2c == 0x0c || *slot_2c == 0x0e) {
            uint32_t tmp = *slot_28;
            *slot_28 = 1;
            *slot_24 = tmp;
        }
        uVar6 = *slot_28;
        uVar8 = *slot_24;
    }

    uint32_t ecx = GAME_VAR(uint32_t, Command_State);
    uint32_t ebp = ecx & 0x7fu;
    if (ebp > 4u) return;

    switch (ebp) {
    case 0:
        ecx = ecx ^ (((ecx + 1) ^ ecx) & 0x7fu);
        GAME_VAR(uint32_t, Command_State) = ecx;
        /* fall through */
    case 1: {
        uint32_t base = GAME_VAR(uint32_t, 0x5f3280);
        uint32_t it = *(uint32_t *)(base + 0x132c);
        uint32_t end = *(uint32_t *)(base + 0x1330);
        if (it != end) {
            for (;;) {
                uint32_t obj = *(uint32_t *)(it + 4);
                uint32_t vt = *(uint32_t *)obj;
                if ((uint8_t)CALL_THIS(*(uint32_t *)(vt + 4), obj) != 0)
                    return;
                end = *(uint32_t *)(base + 0x1330);
                it += 0x10;
                if (it == end) break;
            }
        }

        uint32_t ch = ((*slot_1c & 1u) | ((*slot_20 & 1u) << 1));
        uint32_t v = ((ch << 8) | (*(uint8_t *)slot_14));
        v = (v << 6) | (uVar10 & 1u);
        *(uint16_t *)slot_14 = (uint16_t)v;

        uint32_t alloc = CALL(new_54a1d0, 0x188);
        uint32_t result;
        if (alloc != 0) {
            result = CALL(EffectSummonCtor_44fcc0, alloc, uVar3, (uint32_t)slot_14);
        } else {
            result = 0;
        }

        *(uint32_t *)(ref + 4) = 0;
        *(uint32_t *)(ref + 0) = 0x5da438;
        *(uint32_t *)(ref + 0xc) = 0;
        *(uint32_t *)(ref + 0x8) = 0;
        CALL(SharedRef_Set, (uint32_t)ref, result);

        uint32_t base2 = GAME_VAR(uint32_t, 0x5f3280);
        uint32_t vec = base2 + 0x1328;
        uint32_t pos = *(uint32_t *)(vec + 8);
        CALL(Vec16_Insert_40c3e0, vec, pos, (uint32_t)ref);
        CALL(SharedRef_Dtor_40c240, (uint32_t)ref);

        uint32_t base3 = GAME_VAR(uint32_t, 0x5f3280);
        uint32_t obj3 = base3 + 0x3c;
        uint32_t vt3 = *(uint32_t *)obj3;
        CALL_THIS(*(uint32_t *)(vt3 + 0x24), obj3, uVar3);

        uint32_t dat = GAME_VAR(uint32_t, Command_State) & 0xffffc07fu;
        dat = dat ^ (((dat + 1) ^ dat) & 0x7fu);
        GAME_VAR(uint32_t, Command_State) = dat;
        return;
    }
    case 2: {
        uint32_t edx = ecx & 0xffffff80u;
        edx += 0x80u;
        edx ^= ecx;
        edx &= 0x3f80u;
        ecx ^= edx;
        GAME_VAR(uint32_t, Command_State) = ecx;
        if ((ecx & 0x3f80u) < 0x400u)
            return;
        ecx &= 0xffffc07fu;
        ecx = ecx ^ (((ecx + 1) ^ ecx) & 0x7fu);
        GAME_VAR(uint32_t, Command_State) = ecx;
        return;
    }
    case 3: {
        uint32_t eax = (uVar6 & 0xffu) | ((*slot_20) << 9);
        eax = (eax << 5) | (*slot_2c & 0x1fu);
        eax = (eax << 1) | (uVar8 & 1u);
        *(uint16_t *)slot_28 = (uint16_t)eax;

        uint32_t alcomb = (*slot_1c & 1u) | ((*slot_20 & 1u) << 1);
        uint32_t v = ((alcomb << 8) | (*(uint8_t *)slot_14));
        v = (v << 6) | (uVar10 & 1u);
        *(uint16_t *)slot_2c = (uint16_t)v;

        CALL(sub_40ce10, uVar3, (uint32_t)slot_28, (uint32_t)slot_2c);
        uint32_t dat = GAME_VAR(uint32_t, Command_State);
        dat = dat ^ (((dat + 1) ^ dat) & 0x7fu);
        GAME_VAR(uint32_t, Command_State) = dat;
        return;
    }
    case 4: {
        uint32_t base = GAME_VAR(uint32_t, 0x5f3280);
        uint32_t it = *(uint32_t *)(base + 0x132c);
        uint32_t end = *(uint32_t *)(base + 0x1330);
        if (it != end) {
            for (;;) {
                uint32_t obj = *(uint32_t *)(it + 4);
                uint32_t vt = *(uint32_t *)obj;
                if ((uint8_t)CALL_THIS(*(uint32_t *)(vt + 4), obj) != 0)
                    return;
                end = *(uint32_t *)(base + 0x1330);
                it += 0x10;
                if (it == end) break;
            }
        }
        CALL(Hand_CloseGaps, uVar10);
        CALL(Place_PutMonster, uVar10, *slot_14, (uint32_t)slot_18, *slot_1c, *slot_20, uVar10);
        uint32_t dat = GAME_VAR(uint32_t, Command_State);
        dat &= 0xffffbfffu;
        GAME_VAR(uint32_t, Command_State) = dat;
        return;
    }
    }
    return;
}
