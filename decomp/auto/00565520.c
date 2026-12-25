#include "../decomp.h"

/* MSVC6 std::map<uint,...>::insert_unique-style lookup: finds the insert position for a key and inserts it if the key is not present; writes {iterator, inserted} to out */
GAME_FN(0x565520, THISCALL, void, Map_InsertUnique_565520, (uint32_t *self, uint32_t *out, uint32_t *key)) {
    uint32_t lock;
    uint32_t local4 = 0;
    uint32_t *p3 = key;
    uint32_t *head = (uint32_t *)self[1];
    uint32_t *esi = (uint32_t *)head[1];
    uint32_t *edi;
    uint32_t *it;
    uint32_t *nil;
    uint32_t bl = 1;
    uint32_t *r;

    CALL(CritSec_Enter, &lock);
    nil = GAME_VAR(uint32_t *, 0xa53744);
    edi = head;
    if (esi != nil) {
        do {
            edi = esi;
            bl = (*p3 < edi[3]) ? 1 : 0;
            if (bl) esi = (uint32_t *)edi[0];
            else esi = (uint32_t *)edi[2];
        } while (esi != nil);
    }
    CALL_THIS(AT_sub_5c1ec9, &lock);

    if (*(uint8_t *)((uint8_t *)self + 8) != 0) {
        r = (uint32_t *)CALL(RbTree_Insert_565d30, self, &p3, esi, edi, p3);
        local4 = (local4 & ~0xffu) | 1;
        out[0] = *r;
        out[1] = local4;
        return;
    }
    it = edi;
    if (bl) {
        if (edi == *(uint32_t **)(((uint32_t *)self[1])[0] ? (uint32_t)0 : 0) || 1) {
            if (edi == (uint32_t *)((uint32_t *)self[1])[0]) {
                r = (uint32_t *)CALL(RbTree_Insert_565d30, self, &p3, esi, edi, p3);
                local4 = (local4 & ~0xffu) | 1;
                out[0] = *r;
                out[1] = local4;
                return;
            }
        }
        CALL(Previous_0x5660e0, &it);
    }
    if (it[3] < *p3) {
        r = (uint32_t *)CALL(RbTree_Insert_565d30, self, &p3, esi, edi, p3);
        local4 = (local4 & ~0xffu) | 1;
        out[0] = *r;
        out[1] = local4;
        return;
    }
    local4 = local4 & ~0xffu;
    out[0] = (uint32_t)it;
    out[1] = local4;
}
