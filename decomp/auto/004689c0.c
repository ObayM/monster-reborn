#include "../decomp.h"

/* processes a list of unit entries for the selected side, creating/updating cards */
GAME_FN(0x4689c0, THISCALL, void, DeckTable_UndoOrRedo, (uint32_t self, uint32_t arg))
{
    uint8_t flag = (uint8_t)arg;
    uint32_t obj;

    if (flag != 0)
        obj = CALL(UndoRing_StepForward, self + 0x964);
    else
        obj = CALL(UndoRing_StepBack, self + 0x964);

    if (obj == 0)
        return;

    uint8_t *frame = (uint8_t *)guest_frame();
    uint32_t *B_slot = (uint32_t *)(frame + 0x0c);
    uint32_t *A_slot = (uint32_t *)(frame + 0x10);
    uint32_t *obj_slot = (uint32_t *)(frame + 0x14);
    uint32_t *count_slot = (uint32_t *)(frame + 0x40);

    *obj_slot = obj;

    uint32_t a_val, b_val;
    if (flag != 0) {
        a_val = FIELD(uint32_t, obj, 0x14);
        b_val = FIELD(uint32_t, obj, 0x10);
    } else {
        a_val = FIELD(uint32_t, obj, 0x10);
        b_val = FIELD(uint32_t, obj, 0x14);
    }
    *A_slot = a_val;
    *B_slot = b_val;

    int32_t count;
    uint32_t begin = FIELD(uint32_t, obj, 0x4);
    if (begin == 0) {
        count = 0;
    } else {
        count = ((int32_t)FIELD(uint32_t, obj, 0x8) - (int32_t)begin) >> 3;
    }
    *count_slot = (uint32_t)count;

    if (count > 0) {
        uint32_t arr[4];
        arr[0] = ORIG_STACK(uint32_t, 0x2c);
        uint32_t uVar8 = ORIG_STACK(uint32_t, 0x1c);

        int32_t offset = 0;
        int32_t idx = 1;

        for (;;) {
            uint32_t cur_obj = *obj_slot;
            uint32_t elem = FIELD(uint32_t, cur_obj, 0x4) + (uint32_t)offset;
            int32_t runLen = 0;
            int32_t matchCount = 0;

            uint32_t elemObj = FIELD(uint32_t, elem, 0x4);
            uint32_t id = FIELD(uint32_t, elemObj, 0x0);

            if (idx < count) {
                uint32_t p = elem + 0xc;
                int32_t k = idx;
                while (k < count) {
                    uint32_t nextObj = FIELD(uint32_t, p, 0x0);
                    if (id != FIELD(uint32_t, nextObj, 0x0))
                        break;
                    p += 8;
                    runLen++;
                    k++;
                }
            }

            if (*B_slot == 3) {
                CALL(DeckTable_ChangeCount, self, id, 3, 0xffffffffu);
                DeckTable_TrunkChanged = 1;
            } else {
                int found = 0;
                uint32_t listBase = self + (*B_slot) * 16u;
                uint32_t listBegin = FIELD(uint32_t, listBase, 0x24);
                uint32_t listEnd = FIELD(uint32_t, listBase, 0x28);
                uint32_t it = listBegin;

                while (it != listEnd) {
                    uint32_t itemObj = FIELD(uint32_t, it, 0x4);
                    if (FIELD(uint32_t, itemObj, 0x50) == id) {
                        arr[1 + matchCount] = it;
                        matchCount++;
                        found = 1;
                    }
                    it += 0x10;
                }

                if (found) {
                    uint32_t item = arr[matchCount - runLen];
                    uint32_t itemObj = FIELD(uint32_t, item, 0x4);
                    arr[0] = FIELD(uint32_t, itemObj, 0x54);
                    uVar8 = FIELD(uint32_t, itemObj, 0x58);
                    CALL(DeckTable_RemoveTile, self, item, *B_slot);
                }
            }

            if (*A_slot == 3) {
                CALL(DeckTable_ChangeCount, self, id, 3, 1);
                DeckTable_TrunkChanged = 1;
                CALL(DeckTable_AddFlyingTile, self + 0xbe0, id, arr[0], uVar8, 900, 300);
            } else {
                uint32_t card = CALL(DeckTable_AddTile, self, id, (uint32_t)A_slot, 1);
                FIELD(uint32_t, card, 0x20) = 0;
                FIELD(uint8_t, card, 0x84) = 1;

                if (*B_slot == 3) {
                    FIELD(uint32_t, card, 0x80) = 0x100;
                    FIELD(uint32_t, card, 0x5c) = 0x384;
                    FIELD(uint32_t, card, 0x54) = 0x384;
                    FIELD(uint32_t, card, 0x64) = 0x384;
                    FIELD(uint32_t, card, 0x60) = 0x12c;
                    FIELD(uint32_t, card, 0x58) = 0x12c;
                    FIELD(uint32_t, card, 0x68) = 0x12c;
                } else {
                    FIELD(uint32_t, card, 0x5c) = arr[0];
                    FIELD(uint32_t, card, 0x54) = arr[0];
                    FIELD(uint32_t, card, 0x64) = arr[0];
                    FIELD(uint32_t, card, 0x60) = uVar8;
                    FIELD(uint32_t, card, 0x58) = uVar8;
                    FIELD(uint32_t, card, 0x68) = uVar8;
                    FIELD(uint32_t, card, 0x80) = 0x100;
                }
            }

            int32_t oldIdx = idx;
            idx++;
            offset += 8;
            if (oldIdx >= count)
                break;
        }
    }

    if (FIELD(uint32_t, self, 0x8ec) == 1) {
        uint32_t a_final = *A_slot;
        uint32_t count_final = *count_slot;
        CALL(DeckTable_ChangeSideBalance, self, a_final, count_final, (uint32_t)count_slot);
    }

    CALL(DeckTable_LayoutRow, self, *B_slot);
    CALL(DeckTable_LayoutRow, self, *A_slot);
}
