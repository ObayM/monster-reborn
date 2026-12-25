#include "../decomp.h"

typedef struct RefNode RefNode;
struct RefNode {
    uint32_t vtbl;      /* 0x00 */
    uint32_t obj;       /* 0x04 */
    RefNode *next;      /* 0x08 */
    RefNode *prev;      /* 0x0c */
};
_Static_assert(offsetof(RefNode, obj) == 4 && offsetof(RefNode, next) == 8 && offsetof(RefNode, prev) == 0xc, "RefNode");

/* copies the ref node at the selected index of the vector at +0xdc8 into a local, runs two calls with it, then releases it */
GAME_FN(0x472060, THISCALL, void, ListScreen_TakeChosenName, (uint8_t *self)) {
    RefNode local;
    int32_t idx;
    local.vtbl = ADDR(SharedRef_StringVtable);
    local.obj = 0;
    local.next = NULL;
    local.prev = NULL;
    idx = FIELD(int32_t, self, 0x268);
    if (idx >= 0) {
        uint32_t begin = FIELD(uint32_t, self, 0xdc8);
        int32_t count;
        if (begin == 0) {
            count = 0;
        } else {
            count = ((int32_t)(FIELD(uint32_t, self, 0xdcc) - begin)) >> 4;
        }
        if (count > idx) {
            RefNode *elem = (RefNode *)(uint32_t)(FIELD(uint32_t, self, 0xdc8) + ((uint32_t)idx << 4));
            if (&local != elem) {
                uint32_t tmp[4];
                uint32_t p;
                CALL_THIS(GAME_VAR(uint32_t, 0x5db8ec), &local);
                if (elem->next != NULL) {
                    local.next = elem;
                    local.prev = elem->prev;
                    elem->prev->next = &local;
                    elem->prev = &local;
                }
                local.obj = elem->obj;
                p = CALL(SharedRef_GetObject, &local);
                tmp[0] = *(uint8_t *)p;
                tmp[1] = 0;
                tmp[2] = 0;
                tmp[3] = 0;
                CALL(String_AssignSub, tmp, p, 0, String_NoPosition);
                CALL(ListScreen_SetName, self, tmp[0], tmp[1], tmp[2], tmp[3]);
            } else {
                uint32_t tmp[4];
                uint32_t p = CALL(SharedRef_GetObject, &local);
                tmp[0] = *(uint8_t *)p;
                tmp[1] = 0;
                tmp[2] = 0;
                tmp[3] = 0;
                CALL(String_AssignSub, tmp, p, 0, String_NoPosition);
                CALL(ListScreen_SetName, self, tmp[0], tmp[1], tmp[2], tmp[3]);
            }
        }
    }
    local.vtbl = ADDR(SharedRef_StringVtable);
    if (local.next != NULL) {
        if (local.next == &local) {
            if (local.obj != 0) {
                CALL(String_Tidy, local.obj, 1);
                CALL(Mem_Free, local.obj);
                return;
            }
        } else {
            local.next->prev = local.prev;
            local.prev->next = local.next;
        }
    }
}
