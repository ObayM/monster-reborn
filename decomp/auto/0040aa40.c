#include "../decomp.h"

/* 128-state tick handler: resolves an id, spawns per-slot shared refs, or drains the shared-ref vector */
typedef struct SharedNode SharedNode;
struct SharedNode {
    uint32_t vtbl; /* 0x00 */
    uint32_t obj;  /* 0x04 */
    uint32_t next; /* 0x08 */
    uint32_t prev; /* 0x0c */
};
_Static_assert(offsetof(SharedNode, vtbl) == 0 && offsetof(SharedNode, obj) == 4 &&
               offsetof(SharedNode, next) == 8 && offsetof(SharedNode, prev) == 0xc, "SharedNode");

static uint32_t SharedNode_BumpState(void) {
    uint32_t a = GAME_VAR(uint32_t, 0xa558ac);
    uint32_t t = ((a + 1u) ^ a) & 0x7fu;
    uint32_t n = a ^ t;
    GAME_VAR(uint32_t, 0xa558ac) = n;
    return n;
}

GAME_FN(0x40aa40, CDECLCALL, uint32_t, GameTickState_40aa40, (void)) {
    uint32_t word0 = GAME_VAR(uint32_t, 0xa550a0);
    uint32_t bit15 = (word0 & 0x8000u) >> 15;
    uint32_t ret = CALL_CDECL(0x402460, word0 >> 16);
    uint32_t id = ret & 0xffffu;
    uint32_t slotB = GAME_VAR(uint32_t, 0xa550a4) & 0xffffu;
    uint32_t state = GAME_VAR(uint32_t, 0xa558ac) & 0x7fu;

    if (state == 0) {
        if (CALL_CDECL(0x402690, id) != 0) {
            uint32_t r2 = CALL_CDECL(0x4022e0, id) & 0xffffu;
            CALL_CDECL(0x403bf0, bit15, r2);
        }
        return SharedNode_BumpState();
    }

    if (state == 1) {
        uint32_t base = GAME_VAR(uint32_t, 0x5f3280);
        uint32_t esi = *(uint32_t *)(base + 0x132c);
        uint32_t endp = *(uint32_t *)(base + 0x1330);
        if (esi != endp) {
            do {
                uint32_t obj = *(uint32_t *)(esi + 4);
                uint32_t vt = *(uint32_t *)obj;
                uint32_t r = CALL_THIS(*(uint32_t *)(vt + 4), obj);
                if ((uint8_t)r != 0) return r;
                esi += 0x10;
                endp = *(uint32_t *)(base + 0x1330);
            } while (esi != endp);
        }

        int32_t count = 0;
        int32_t start, endVal;
        if (CALL_CDECL(0x402690, id) != 0) {
            start = 0;
            endVal = 4;
        } else {
            start = 5;
            endVal = 10;
        }

        SharedNode *node = (SharedNode *)((uint8_t *)guest_frame() + 0x30);
        uint8_t *outSlot = (uint8_t *)guest_frame() + 0x12;

        for (uint32_t i = 0; i < 2; i++) {
            if (slotB == 0 && i != bit15) continue;
            if (start > endVal) continue;

            uint32_t ptr = 0xa55e00u + (uint32_t)start * 0x90u + (i & 1u) * 0xD44u;
            for (int32_t k = start; k <= endVal; k++) {
                if ((*(uint32_t *)(ptr - 0x8c) & 0xfffu) == id) {
                    uint32_t a = *(uint32_t *)ptr;
                    uint8_t b = *(uint8_t *)(ptr - 0x86);
                    uint32_t t = ((uint32_t)(b >> 1)) & ~(a >> 5) & ~(a >> 1);
                    if ((t & 1u) != 0) {
                        uint32_t slot = CALL_CDECL(0x41cee0, (int32_t)i, k, 0);
                        if (slot != 0) {
                            uint32_t p = CALL_CDECL(0x54a1d0, 0x12cu);
                            uint32_t obj;
                            if (p != 0) {
                                uint32_t fld = CALL_THIS(0x418b50, slot, (uint32_t)(uintptr_t)outSlot);
                                obj = CALL_THIS(0x450260, p, id, fld);
                            } else {
                                obj = 0;
                            }

                            uint32_t base2 = GAME_VAR(uint32_t, 0x5f3280);
                            uint32_t vec = base2 + 0x1328u;

                            CALL_THIS(0x40c3b0, node, 0, 0);
                            uint32_t nvt = node->vtbl;
                            CALL_THIS(*(uint32_t *)(nvt + 4), node);

                            if (obj != 0) {
                                node->obj = obj;
                                node->prev = (uint32_t)(uintptr_t)node;
                                node->next = (uint32_t)(uintptr_t)node;
                            }

                            uint32_t vecEnd = *(uint32_t *)(vec + 8);
                            CALL_THIS(0x40c3e0, vec, vecEnd, (uint32_t)(uintptr_t)node);
                            CALL_THIS(0x40c240, node);
                            count++;
                        }
                    }
                }
                ptr += 0x90u;
            }
        }

        if (count == 0) {
            uint32_t p = CALL_CDECL(0x54a1d0, 0x134u);
            uint32_t obj;
            if (p != 0) {
                obj = CALL_THIS(0x450730, p, id);
            } else {
                obj = 0;
            }

            uint32_t base3 = GAME_VAR(uint32_t, 0x5f3280);
            uint32_t vec = base3 + 0x1328u;

            node->obj = 0;
            node->prev = 0;
            node->next = 0;
            node->vtbl = 0x5da438u;
            CALL_THIS(0x544120, node, obj);

            uint32_t vecEnd = *(uint32_t *)(vec + 8);
            CALL_THIS(0x40c3e0, vec, vecEnd, (uint32_t)(uintptr_t)node);
            CALL_THIS(0x40c240, node);
        }

        {
            uint32_t base4 = GAME_VAR(uint32_t, 0x5f3280);
            uint32_t vt = *(uint32_t *)(base4 + 0x3c);
            CALL_THIS(*(uint32_t *)(vt + 0x24), base4 + 0x3c, id);
        }
        return SharedNode_BumpState();
    }

    if (state == 2) {
        uint32_t base = GAME_VAR(uint32_t, 0x5f3280);
        uint32_t esi = *(uint32_t *)(base + 0x132c);
        uint32_t endp = *(uint32_t *)(base + 0x1330);
        if (esi != endp) {
            do {
                uint32_t obj = *(uint32_t *)(esi + 4);
                uint32_t vt = *(uint32_t *)obj;
                uint32_t r = CALL_THIS(*(uint32_t *)(vt + 4), obj);
                if ((uint8_t)r != 0) return r;
                esi += 0x10;
                endp = *(uint32_t *)(base + 0x1330);
            } while (esi != endp);
        }
        uint32_t n = GAME_VAR(uint32_t, 0xa558ac) & ~0x4000u;
        GAME_VAR(uint32_t, 0xa558ac) = n;
        return n;
    }

    return state - 2u;
}
