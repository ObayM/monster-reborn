#include "../decomp.h"

/* updates a packed game record and advances the low 7-bit state counter */
GAME_FN(0x409240, CDECLCALL, void, sub_409240, (void)) {
    uint32_t orig0c = ORIG_STACK(uint32_t, 0x0c);
    uint32_t wA = (uint32_t)GAME_VAR(uint16_t, Event_Arg2);
    uint32_t pWord = (uint32_t)GAME_VAR(uint16_t, Event_Arg1);
    uint32_t q = (uint32_t)GAME_VAR(uint16_t, Event_Arg3);

    uint32_t pPlayer = wA & 1u;
    uint32_t field = (wA >> 1) & 0x7fu;
    uint32_t pb = pWord & 1u;
    uint32_t half = (pWord >> 1) & 0x7fu;
    uint32_t sum = (pWord >> 8) + half;
    uint32_t Z = pWord >> 8;
    uint32_t C = half;
    if (sum <= 10u) {
        Z = 0;
        C = sum;
    }
    uint32_t wAhigh = wA >> 8;

    uint32_t state = GAME_VAR(uint32_t, Command_State);
    uint32_t mode = state & 0x7fu;
    if (mode != 0u) {
        if (mode == 1u) {
            GAME_VAR(uint32_t, Command_State) = state & 0xffffbfffu;
        }
        return;
    }

    uint32_t qbits = (((q >> 5) & 1u) << 1) | ((q >> 4) & 1u);
    uint32_t *pu = (uint32_t *)CALL(Card_At, pb, C, Z);
    uint32_t oldv = *pu;
    uint32_t newv = (((((q & 1u) << 3) | (qbits & 3u)) << 19) |
                     (oldv & 0xff07ffffu));
    *pu = newv;

    if (pb == pPlayer && (int32_t)C < 5 && field == 0xeu) {
        if ((q & 8u) == 0u) {
            uint32_t id = (uint16_t)CALL(Card_Kind, newv & 0xfffu);
            int set = (id < 0x780u);
            if (!set) {
                id = (uint16_t)CALL(Card_Kind, (*pu) & 0xfffu);
                set = (id > 0x783u);
            }
            if (set) {
                uint32_t *ps = (uint32_t *)(Player_State + pb * 0xd44u);
                *ps = *ps | 0x01000000u;
            }
        }
    }

    if (field >= 0xbu && field <= 0xdu) {
        *pu = newv & 0xffe7bfffu;
    }

    CALL(Card_Copy, (uint32_t *)0x00a558b0, pu);

    uint32_t ebx = wAhigh;
    switch (field) {
    case 0xbu:
        ebx = (uint32_t)*(uint8_t *)(Player_HandCount + pPlayer * 0xd44u);
        CALL(Player_SetFlag, pPlayer, 4, 1);
        break;
    case 0xcu:
        if (ebx != 0u) {
            ebx = ((uint32_t)*(uint16_t *)(Player_GraveCount + pPlayer * 0xd44u)) >> 8;
        }
        break;
    case 0xdu:
        if (ebx != 0u) {
            ebx = ((uint32_t)*(uint16_t *)(Player_HandCount + pPlayer * 0xd44u)) >> 8;
        }
        break;
    case 0xeu:
        if (ebx != 0u) {
            ebx = (uint32_t)*(uint8_t *)(Player_GraveCount + pPlayer * 0xd44u);
        }
        break;
    case 0xfu:
        if (ebx != 0u) {
            ebx = (uint32_t)*(uint8_t *)(Player_BanishedCount + pPlayer * 0xd44u);
        }
        break;
    }

    uint32_t ecx0 = (((pb ^ (uint8_t)orig0c) & 1u) ^ orig0c) & 0xc001u;
    uint32_t base1 = (((Z & 0xffu) << 5) | (C & 0x1fu)) << 1;
    uint16_t L1 = (uint16_t)(base1 | ecx0);

    uint32_t r = CALL(Card_IsInDefense, L1 & 1u, (L1 >> 1) & 0x1fu,
                            (L1 >> 6) & 0xffu);
    L1 = (uint16_t)((L1 & 0xbfffu) | ((r & 1u) << 14));

    r = CALL(Card_IsFaceUp, L1 & 1u, (L1 >> 1) & 0x1fu,
                   (L1 >> 6) & 0xffu);
    L1 = (uint16_t)((L1 & 0x7fffu) | (r << 15));

    uint32_t base2 = ((((ebx & 0xffu) << 5) | (field & 0x1fu)) << 1);
    uint32_t bits2 = ((((pPlayer ^ (Z & 0xffu)) & 1u) ^ Z) & 0xc001u);
    uint16_t L2 = (uint16_t)(base2 | bits2);

    CALL(Card_TakeAway, L1 & 1u, (L1 >> 1) & 0x1fu,
               (L1 >> 6) & 0xffu);

    uint32_t cval = (field == 0xfu) ? 0u : (((uint32_t)L2 >> 6) & 0xffu);
    if ((q & 0x40u) != 0u) {
        uint8_t cl = (uint8_t)(((uint8_t)C) << 2);
        uint8_t al = (uint8_t)(((L1 >> 14) & 1u) | cl);
        al = (uint8_t)((al << 1) | ((L1 >> 15) & 1u));
        al = (uint8_t)((al << 1) | (pb & 0xfu));
        cval = ((uint32_t)al << 8) | 0x40u;
    }

    CALL(Card_PutAt, L2 & 1u, (L2 >> 1) & 0x1fu, cval,
               (uint32_t *)0x00a558b0);

    r = CALL(Card_IsInDefense, L2 & 1u, (L2 >> 1) & 0x1fu,
                   (L2 >> 6) & 0xffu);
    L2 = (uint16_t)((L2 & 0xbfffu) | ((r & 1u) << 14));

    r = CALL(Card_IsFaceUp, L2 & 1u, (L2 >> 1) & 0x1fu,
                   (L2 >> 6) & 0xffu);
    L2 = (uint16_t)((L2 & 0x7fffu) | (r << 15));

    CALL(Command_ShowCardMove, GAME_VAR(uint32_t, Card_Moving) & 0xfffu, &L1, &L2);

    uint32_t st = GAME_VAR(uint32_t, Command_State);
    st = st ^ (((st + 1u) ^ st) & 0x7fu);
    GAME_VAR(uint32_t, Command_State) = st;
}
