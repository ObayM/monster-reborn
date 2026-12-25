#include "../decomp.h"

/* destructor: tears down the three lists, sub-objects and base parts of an object */
GAME_FN(0x4a8800, THISCALL, uint32_t, Display_Destruct, (uint8_t *self)) {
    uint32_t iter, tmp1, tmp2;
    uint32_t head, *p;
    uint8_t *lst;
    uint8_t *sub;

    FIELD(uint32_t, self, 0) = ADDR(Display_Vtable);
    CALL(Timer_EndPeriod);
    CALL(WindowHandlers_RemoveForCurrentThread, self);
    CALL(ThreadTable_ClearDisplay, self);

    sub = self + 0x1e4;
    FIELD(uint32_t, sub, 0) = ADDR(RectList_Vtable);
    CALL(Vector_DestroyAll, sub + 0x3c);
    FIELD(uint32_t, sub + 0x1c, 0) = ADDR(ScoreArray_Vtable);
    CALL(SharedBuffer_Release, sub + 0x1c);
    FIELD(uint32_t, sub + 0x1c, 0) = ADDR(PacketBase_Vtable);
    FIELD(uint32_t, sub + 4, 0) = ADDR(RectArray_Vtable);
    CALL(SharedBuffer_Release, sub + 4);
    FIELD(uint32_t, sub + 4, 0) = ADDR(PacketBase_Vtable);

    /* list at 0x1d4 */
    head = FIELD(uint32_t, self, 0x1d8);
    lst = self + 0x1d4;
    iter = FIELD(uint32_t, (uint8_t *)head, 0);
    while (iter != head) {
        p = (uint32_t *)CALL(List_PopHead, &iter, &tmp1, 0);
        CALL(WindowHandlers_RemoveNode, lst, &tmp2, *p);
    }
    CALL(Mem_Free, FIELD(uint32_t, lst, 4));
    FIELD(uint32_t, lst, 4) = 0;
    FIELD(uint32_t, lst, 8) = 0;

    /* list at 0x1c8 */
    head = FIELD(uint32_t, self, 0x1cc);
    lst = self + 0x1c8;
    iter = FIELD(uint32_t, (uint8_t *)head, 0);
    while (iter != head) {
        p = (uint32_t *)CALL(List_PopHead, &iter, &tmp1, 0);
        CALL(WindowHandlers_RemoveNode, lst, &tmp2, *p);
    }
    CALL(Mem_Free, FIELD(uint32_t, lst, 4));
    FIELD(uint32_t, lst, 4) = 0;
    FIELD(uint32_t, lst, 8) = 0;

    /* list at 0x1bc */
    head = FIELD(uint32_t, self, 0x1c0);
    lst = self + 0x1bc;
    iter = FIELD(uint32_t, (uint8_t *)head, 0);
    while (iter != head) {
        uint32_t cur = iter;
        iter = FIELD(uint32_t, (uint8_t *)cur, 0);
        CALL(WindowHandlers_RemoveNode, lst, &tmp1, cur);
    }
    CALL(Mem_Free, FIELD(uint32_t, lst, 4));
    FIELD(uint32_t, lst, 4) = 0;
    FIELD(uint32_t, lst, 8) = 0;

    CALL(Clipper_Destruct, self + 0x1a0);
    CALL(Surface_Destruct, self + 0x120);
    CALL(Surface_Destruct, self + 0xa0);
    CALL(Surface_Destruct, self + 0x20);
    return CALL(DirectDraw_Destruct, self + 4);
}
