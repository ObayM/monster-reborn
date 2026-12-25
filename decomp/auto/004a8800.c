#include "../decomp.h"

/* destructor: tears down the three lists, sub-objects and base parts of an object */
GAME_FN(0x4a8800, THISCALL, uint32_t, sub_4a8800, (uint8_t *self)) {
    uint32_t iter, tmp1, tmp2;
    uint32_t head, *p;
    uint8_t *lst;
    uint8_t *sub;

    FIELD(uint32_t, self, 0) = 0x5dc6d0;
    CALL(Timer_EndPeriod);
    CALL(sub_494000, self);
    CALL(ClearThreadEntries_494410, self);

    sub = self + 0x1e4;
    FIELD(uint32_t, sub, 0) = 0x5dc6e0;
    CALL(Vector_DestroyAll, sub + 0x3c);
    FIELD(uint32_t, sub + 0x1c, 0) = 0x5dc6e8;
    CALL(SharedHandle_Release, sub + 0x1c);
    FIELD(uint32_t, sub + 0x1c, 0) = STR(0x5daf3c, " >D");
    FIELD(uint32_t, sub + 4, 0) = 0x5dc6e4;
    CALL(SharedHandle_Release, sub + 4);
    FIELD(uint32_t, sub + 4, 0) = STR(0x5daf3c, " >D");

    /* list at 0x1d4 */
    head = FIELD(uint32_t, self, 0x1d8);
    lst = self + 0x1d4;
    iter = FIELD(uint32_t, (uint8_t *)head, 0);
    while (iter != head) {
        p = (uint32_t *)CALL(List_PopHead, &iter, &tmp1, 0);
        CALL(List_RemoveNode, lst, &tmp2, *p);
    }
    CALL(sub_54a2d0, FIELD(uint32_t, lst, 4));
    FIELD(uint32_t, lst, 4) = 0;
    FIELD(uint32_t, lst, 8) = 0;

    /* list at 0x1c8 */
    head = FIELD(uint32_t, self, 0x1cc);
    lst = self + 0x1c8;
    iter = FIELD(uint32_t, (uint8_t *)head, 0);
    while (iter != head) {
        p = (uint32_t *)CALL(List_PopHead, &iter, &tmp1, 0);
        CALL(List_RemoveNode, lst, &tmp2, *p);
    }
    CALL(sub_54a2d0, FIELD(uint32_t, lst, 4));
    FIELD(uint32_t, lst, 4) = 0;
    FIELD(uint32_t, lst, 8) = 0;

    /* list at 0x1bc */
    head = FIELD(uint32_t, self, 0x1c0);
    lst = self + 0x1bc;
    iter = FIELD(uint32_t, (uint8_t *)head, 0);
    while (iter != head) {
        uint32_t cur = iter;
        iter = FIELD(uint32_t, (uint8_t *)cur, 0);
        CALL(List_RemoveNode, lst, &tmp1, cur);
    }
    CALL(sub_54a2d0, FIELD(uint32_t, lst, 4));
    FIELD(uint32_t, lst, 4) = 0;
    FIELD(uint32_t, lst, 8) = 0;

    CALL(Destructor_4a6310, self + 0x1a0);
    CALL(sub_4a9db0, self + 0x120);
    CALL(sub_4a9db0, self + 0xa0);
    CALL(sub_4a9db0, self + 0x20);
    return CALL(sub_4a6010, self + 4);
}
