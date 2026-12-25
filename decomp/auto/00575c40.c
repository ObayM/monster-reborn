#include "../decomp.h"

/* checks a card slot and posts UI refresh events through Event_Post */
GAME_FN(0x575c40, CDECLCALL, uint32_t, sub_575c40, (uint32_t param_1, uint32_t *param_2)) {
    volatile uint16_t *pw = (volatile uint16_t *)param_2;
    volatile uint8_t *row = (volatile uint8_t *)(Player_HandCount + (param_1 & 1u) * 0xd44u);

    if ((int32_t)CALL(sub_56cb40, param_1, (uint32_t)param_2) < 0)
        return 0;

    uint32_t id = (uint32_t)(*pw) & 0xfffu;
    uint32_t bVar1 = (uint32_t)(*row);
    uint32_t r1 = CALL(Card_IsFusion, id);

    uint32_t d = *(volatile uint32_t *)param_2;

    uint32_t v = (11u + (r1 != 0 ? 1u : 0u)) | (bVar1 << 7);
    uint32_t arg3 = (v << 1) | (param_1 & 1u);

    uint32_t al = (((d >> 24) & 0x7fu) << 1);
    al = (al + ((d >> 12) & 1u)) & 0xffu;
    uint32_t cl = (param_1 & 1u) | 0x1cu;
    uint32_t arg2 = (al << 8) | cl;

    CALL(Event_Post_5b9170, 0x8eu, arg2, arg3, 0u);

    uint32_t id2 = (uint32_t)(*pw) & 0xfffu;
    uint32_t r2 = CALL(Card_IsFusion, id2);
    if (r2 != 0)
        return 1;

    uint32_t b2 = (uint32_t)(*row);
    uint32_t id3 = (uint32_t)(*pw) & 0xfffu;
    uint32_t cardId = CALL(Card_Kind, id3);

    uint32_t flags = ((param_1 != 0) ? 0x8000u : 0u) | 0x1fu;
    CALL(Event_Post_5b9170, flags, cardId, b2, 0u);
    return 1;
}
