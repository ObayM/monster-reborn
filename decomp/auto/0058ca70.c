#include "../decomp.h"

/* Builds/variant-selects an event and dispatches up to five slot effects for a card. */
typedef struct CardActionParam {
    uint16_t id;     /* 0x00 */
    uint16_t word2;  /* 0x02 */
    uint8_t flags;   /* 0x04 */
} CardActionParam;
_Static_assert(offsetof(CardActionParam, id) == 0 &&
               offsetof(CardActionParam, word2) == 2 &&
               offsetof(CardActionParam, flags) == 4, "CardActionParam");

/* Graceful Dice and Skull Dice */
GAME_FN(0x58ca70, CDECLCALL, uint32_t, Run_RollDice, (CardActionParam *param)) {
    uint32_t r = CALL(Rand_Range, 6);
    uint32_t uVar3 = r + 1;

    if ((param->flags & 4) != 0) {
        return uVar3 & 0xffff0000u;
    }

    uint32_t idArg = (uVar3 & 0xffff0000u) | (uint32_t)param->id;
    uint32_t id = CALL(Card_Kind, idArg) & 0xffffu;

    uint32_t ebx, edi, eax_cmp;
    if (id == 0x4b3u) {
        ebx = (uint32_t)param->word2 & 1u;
        edi = 0xe2u;
        eax_cmp = 0;
    } else if (id == 0x4b4u) {
        ebx = 1u - ((uint32_t)param->word2 & 1u);
        edi = 0xe3u;
        eax_cmp = 0;
    } else {
        ebx = (uint32_t)(uintptr_t)param;
        edi = (uint32_t)(uintptr_t)param;
        eax_cmp = id - 0x4b4u;
    }

    uint32_t evArg1 = ((((eax_cmp & 0xffff0000u) | (uint32_t)param->word2) << 15) | edi);
    uint32_t evArg2 = uVar3;
    uint32_t evArg3 = ((uint32_t)param->word2 >> 1) & 0x1fu;
    CALL(Event_Post, evArg1, evArg2, evArg3, 0);

    uint32_t idx = ebx & 1u;
    uint32_t eax_state = idx;
    uint8_t *p = (uint8_t *)&GAME_VAR(uint8_t, ADDR(Place_Card)) + idx * 0xd44u;

    for (int i = 0; i < 5; i++, p += 0x90) {
        if ((*(uint8_t *)(p + 6) & 2) != 0 && (*(uint32_t *)p & 0xfffu) != 0) {
            uint32_t arg1 = (uint32_t)param->word2 & 1u;
            uint32_t arg2 = (uint32_t)param->id;
            uint32_t arg3 = (((uint32_t)i & 0xffu) << 8) | (ebx & 0xffu);
            uint32_t arg4 = ((uVar3 & 0xffu) << 8) | 0x0cu;
            eax_state = CALL(Place_AddLinkFrom, arg1, arg2, arg3, arg4);
        }
    }

    return eax_state & 0xffff0000u;
}
