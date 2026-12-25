#include "../decomp.h"

/* checks whether a card slot may be activated/used by player; signals reason code 0x10/0x13 to the UI on failure */
GAME_FN(0x56b7d0, CDECLCALL, uint32_t, Card_CanActivate, (uint32_t p1, uint32_t p2, uint32_t p3)) {
    uint32_t buf[3];
    uint32_t pl = p1 & 1;
    uint32_t idx = pl * 0x351 + p2 * 0x24;
    uint32_t w = GAME_VAR(uint32_t, Place_Card + idx * 4);
    uint32_t uVar5 = w & 0xfff;
    uint32_t iVar6 = CALL(Monster_IgnoresSpells, p1, p2);
    uint32_t uVar1, copy4;
    int32_t r;
    int32_t cost;
    uint32_t id;

    if (GAME_VAR(uint32_t, Place_State + idx * 4) & 0x40000)
        goto fail;

    w = GAME_VAR(uint32_t, Place_Card + idx * 4);
    if (CALL(Card_IsProhibited, uVar5, ((w >> 12) & 1) + ((w >> 24) & 0x7f) * 2) != 0) {
        if (p1 != (GAME_VAR(uint32_t, Duel_Seats) & 1))
            return 0;
        CALL(sub_45e240, 0x10);
        return 0;
    }

    CALL(Monster_CalcStats, p1, p2, buf);
    uVar1 = ((buf[0] >> 16) & 0xffff) & 0xff;
    copy4 = buf[1];

    if (iVar6 == 0) {
        if (CALL(Field_CountActiveBelow, p1, 0x4ce, 2) != 0) goto fail;
        if (CALL(Field_CountActiveBelow, 1 - p1, 0x4ce, 2) != 0) goto fail;
        if (CALL(Place_CountAttached, p1, p2, 0x60c) != 0) goto fail;
        if (CALL(Place_CountAttached, p1, p2, 0x58b) != 0) goto fail;
    }
    if (CALL(Place_CountAttached, p1, p2, 0x4dc) != 0) goto fail;
    if (CALL(Place_CountAttached, p1, p2, 0x15c) != 0) goto fail;
    if (CALL(Place_CountAttached, p1, p2, 0x2d9) != 0) goto fail;
    if (CALL(Place_CountAttached, p1, p2, 0x534) != 0) goto fail;

    if ((int32_t)CALL(Field_CountActiveBoth, 0x52b) > 0) {
        if (((uint16_t)CALL(Card_Level, uVar5)) >= 4) goto fail;
    }
    if ((uint16_t)CALL(Card_Kind, uVar5) == 0x5f3) {
        if (CALL(Field_CountMonsters, 1 - p1) == 0) goto fail;
    }
    id = (uint16_t)CALL(Card_Kind, uVar5);
    r = (int32_t)CALL(Field_CountActiveBoth, 0x536);
    if (r - (int32_t)(id == 0x536) > 0) goto fail;

    if (CALL(Place_HasMark, p1, p2, 0x261) != 0) goto fail;

    if (CALL(Field_CountActiveBoth, 0x602) != 0) {
        r = (int32_t)CALL(Player_FindMark, p1, 0x602);
        if (r >= 0) {
            uint32_t w2 = GAME_VAR(uint32_t, Place_Card + idx * 4);
            uint32_t exp = ((w2 >> 12) & 1) + ((w2 >> 24) & 0x7f) * 2;
            uint32_t got = GAME_VAR(uint8_t, 0xa563f1 + (uint32_t)r * 2 + pl * 0xd44);
            if (got != exp) goto fail;
        }
    }

    if (p3 == 0)
        return 1;

    if (iVar6 == 0) {
        if (CALL(Field_CountActiveBelow, 1 - p1, 0x15b, 3) != 0) goto fail;
        if (CALL(Place_CountAttached, p1, p2, 0x417) != 0 && uVar1 != 7) goto fail;
        if ((int32_t)CALL(Field_CountActiveBoth, 0x46b) > 0 && copy4 >= 0x5dc) goto fail;
        if ((int32_t)CALL(Field_CountActive, 1 - p1, 0x548) > 0 && uVar1 == 10) goto fail;
    }

    if (CALL(Race_IsForbidden, uVar1) != 0) goto fail;

    cost = 0;
    id = (uint16_t)CALL(Card_Kind, uVar5);
    switch (id) {
    case 0x226:
        cost = 1000;
        break;
    case 0x2d6:
    case 0x2d7:
    case 0x2d8:
    case 0x2fe:
        cost = 500;
        break;
    case 0x2e8:
    case 0x2f9:
        if (CALL(Field_CountTributes, p1, ((p2 & 0xff) << 8) | (p1 & 0xff)) == 0)
            return 0;
        break;
    default:
        break;
    }

    if (iVar6 == 0) {
        int32_t a = (int32_t)CALL(Field_CountActive, 1 - p1, 0x427);
        uint32_t lim = GAME_VAR(uint16_t, Player_HandCount + pl * 0xd44) >> 8;
        if ((int32_t)lim < a) goto fail;
        a = (int32_t)CALL(Field_CountActiveBoth, 0x42a);
        cost = cost + a * 500;
    }
    if ((int32_t)GAME_VAR(uint16_t, Player_LifePoints + pl * 0xd44) > cost)
        return 1;

fail:
    if (p1 == (GAME_VAR(uint32_t, Duel_Seats) & 1))
        CALL(sub_45e240, 0x13);
    return 0;
}
