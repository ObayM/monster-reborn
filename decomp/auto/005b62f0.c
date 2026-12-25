#include "../decomp.h"

/* state machine that tries to set up/activate a card for player 0/1 and fills UI globals when found */

static void State_Inc_5b62f0(void) {
    uint32_t a = GAME_VAR(uint8_t, 0xa579a2);
    uint32_t cx = (uint8_t)(a ^ (uint8_t)(a + 1));
    GAME_VAR(uint16_t, 0xa579a2) = (uint16_t)(GAME_VAR(uint16_t, 0xa579a2) ^ cx);
}

GAME_FN(0x5b62f0, CDECLCALL, uint32_t, sub_5b62f0, (void)) {
    uint32_t state = GAME_VAR(uint8_t, 0xa579a2);
    uint32_t player = GAME_VAR(uint8_t, 0xa577fa) & 1u;

    if (state == 0) {
        uint32_t addr = 0x5dd3c8;
        do {
            if (CALL(sub_5b5e00, player, addr) != 0)
                return 0;
            addr += 8;
        } while ((int32_t)addr < 0x5dd4c0);
        State_Inc_5b62f0();
    } else if (state == 1) {
        goto L1;
    } else if (state == 2) {
        goto L2;
    } else {
        return 1;
    }

L1: {
    uint32_t id = CALL(Card_FromKind, 0x1a8) & 0xffff;
    if (CALL(Player_CanPayChainEnergy, player, id) == 0)
        goto L1_Fail;
    if (CALL(Player_CountCardsWithId_56d2c0, player, 0x1a8) == 0)
        goto L1_Fail;
    if ((int32_t)CALL(Selection_Build, player, 0x1a8, 0) <= 0)
        goto L1_Fail;
    {
        uint32_t idx = CALL(Hand_FindKind, player, 0x1a8);
        uint32_t card, dval, arg1;
        GAME_VAR(uint8_t, 0xa55c95) |= 0x80;
        CALL(sub_59d040, player);
        CALL(sub_575a10, player, idx);
        card = ((uint32_t *)0xa56434)[idx + 0x351 * player];
        dval = ((card >> 24) & 0x7f) * 2 + ((card >> 12) & 1);
        arg1 = (CALL(Card_FromKind, 0x1a8) & 0xffff) | (player << 31) | 0x4e0000;
        CALL(sub_5ba860, arg1, dval);
        GAME_VAR(uint16_t, 0xa579a2) &= 0xff00;
        return 0;
    }
}
L1_Fail:
    State_Inc_5b62f0();

L2: {
    uint32_t baseOff = player * 0xd44;
    uint32_t count = *(uint8_t *)(Player_HandCount + baseOff);
    uint32_t i;
    for (i = 0; i < count; i++) {
        uint32_t cardid = ((uint32_t *)(Player_Hand + baseOff))[i] & 0xfff;
        uint32_t t = CALL(Card_Kind, cardid) & 0xffff;
        int match = 0;
        if (t <= 0x546) {
            if (t == 0x546 || t == 0x17a || t == 0x34d)
                match = 1;
        } else {
            if (t >= 0x5ea && t <= 0x5ef)
                match = 1;
            else if (t == 0x5f0 && CALL(sub_56cdc0, 1 - player) == 0)
                match = 1;
        }
        if (match) {
            uint32_t act = CALL(CanActivate_5aae00, player, cardid);
            if (act != 0) {
                uint32_t val;
                uint32_t d, f;
                uint32_t old0e, x, old0c, y, w0a, w04, tmp;
                if ((act & 0x400) == 0)
                    val = 1;
                else if ((act & 0x800) == 0)
                    val = 0;
                else
                    val = CALL(sub_5ae270, player, cardid, 1, 0);
                GAME_VAR(uint16_t, 0xa57808) &= 0x00ff;
                GAME_VAR(uint16_t, 0xa57802) = (uint16_t)cardid;
                d = ((uint32_t *)0xa56434)[i + 0x351 * player];
                f = ((d >> 24) & 0x7f) * 2 + ((d >> 12) & 1);
                old0e = GAME_VAR(uint8_t, 0xa5780e);
                x = (f ^ old0e) & 0xff;
                GAME_VAR(uint16_t, 0xa5780e) ^= (uint16_t)x;
                old0c = GAME_VAR(uint8_t, 0xa5780c);
                y = (old0c ^ (i & 0xff)) & 0xff;
                GAME_VAR(uint16_t, 0xa5780c) ^= (uint16_t)y;
                w0a = GAME_VAR(uint16_t, 0xa5780a);
                GAME_VAR(uint16_t, 0xa5780a) = (uint16_t)(((player | 0x16) << 8) | (w0a & 0xff));
                w04 = GAME_VAR(uint16_t, 0xa57804);
                tmp = ((val != 0) ? 1u : 0u) + 10u;
                tmp &= 0xf;
                tmp <<= 3;
                tmp |= (w04 & 0xff87);
                tmp |= 6;
                GAME_VAR(uint16_t, 0xa57804) = (uint16_t)tmp;
                return 0;
            }
        }
    }
    State_Inc_5b62f0();
    return 1;
}
}
