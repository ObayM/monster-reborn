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
GAME_FN(0x472060, THISCALL, void, sub_472060, (uint8_t *self)) {
    RefNode local;
    int32_t idx;
    local.vtbl = 0x5db8e8;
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
                p = CALL(sub_477c20, &local);
                tmp[0] = *(uint8_t *)p;
                tmp[1] = 0;
                tmp[2] = 0;
                tmp[3] = 0;
                CALL(String_AssignSub, tmp, p, 0, GAME_VAR(uint32_t, String_NoPosition));
                CALL(sub_471460, self, tmp[0], tmp[1], tmp[2], tmp[3]);
            } else {
                uint32_t tmp[4];
                uint32_t p = CALL(sub_477c20, &local);
                tmp[0] = *(uint8_t *)p;
                tmp[1] = 0;
                tmp[2] = 0;
                tmp[3] = 0;
                CALL(String_AssignSub, tmp, p, 0, GAME_VAR(uint32_t, String_NoPosition));
                CALL(sub_471460, self, tmp[0], tmp[1], tmp[2], tmp[3]);
            }
        }
    }
    local.vtbl = 0x5db8e8;
    if (local.next != NULL) {
        if (local.next == &local) {
            if (local.obj != 0) {
                CALL(RefString_Release, local.obj, 1);
                CALL(Mem_Free, local.obj);
                return;
            }
        } else {
            local.next->prev = local.prev;
            local.prev->next = local.next;
        }
    }
}
