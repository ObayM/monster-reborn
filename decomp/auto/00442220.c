#include "../decomp.h"

/* shared-reference helper placed on the caller's stack; unlinks itself or frees its object */
typedef struct SharedRef {
    uint32_t vtbl; /* 0x00 */
    uint32_t obj;  /* 0x04 */
    uint32_t next; /* 0x08 */
    uint32_t prev; /* 0x0c */
} SharedRef;
_Static_assert(offsetof(SharedRef, obj) == 4 && offsetof(SharedRef, next) == 8 && offsetof(SharedRef, prev) == 0xc, "SharedRef");

GAME_FN(0x442220, THISCALL, void, sub_442220, (uint8_t *self)) {
    uint32_t this_ = (uint32_t)(uintptr_t)self;

    CALL_THIS(0x4880e0, this_);

    if (self[0x19] != 0) {
        uint32_t v = *(uint32_t *)(self + 0x190) + 1;
        *(uint32_t *)(self + 0x190) = v;
        return;
    }

    if (*(uint32_t *)(self + 0x14) == 0) {
        int do_it = 0;
        if ((uint8_t)CALL_THIS(0x5664a0, GAME_VAR(uint32_t, 0x5f33bc), 3)) {
            do_it = 1;
        } else if ((uint8_t)CALL_THIS(0x5664a0, GAME_VAR(uint32_t, 0x5f33bc), 4)) {
            do_it = 1;
        }
        if (do_it) {
            uint32_t idx;
            if ((uint8_t)CALL_THIS(0x5664a0, GAME_VAR(uint32_t, 0x5f33bc), 3)) {
                int32_t v = *(int32_t *)(self + 0x188);
                if (v < 1) idx = 0x13;
                else idx = (uint32_t)(v - 1);
            } else if ((uint8_t)CALL_THIS(0x5664a0, GAME_VAR(uint32_t, 0x5f33bc), 4)) {
                int32_t v = *(int32_t *)(self + 0x188);
                if (v < 0x13) idx = (uint32_t)(v + 1);
                else idx = 0;
            } else {
                idx = ORIG_STACK(uint32_t, 4);
            }
            uint32_t pair = CALL_THIS(0x442050, this_, (uint32_t)(uintptr_t)((uint8_t *)guest_frame() + 4), idx);
            uint32_t a = *(uint32_t *)(uintptr_t)pair + 0x10;
            uint32_t b = *(uint32_t *)((uintptr_t)pair + 4) + 0x10;
            CALL_FAST(0x47fc80, GAME_VAR(uint32_t, 0x5f33e4), 0, a, b);
            CALL_CDECL(0x44ef40, 0);
        }
    }

    {
        int32_t v188 = *(int32_t *)(self + 0x188);
        if (v188 >= 0 && v188 != *(int32_t *)(self + 0x18c)) {
            SharedRef *sr = (SharedRef *)((uint8_t *)guest_frame() + 0xc);

            CALL_CDECL(0x41af00, (uint32_t)(uintptr_t)sr);

            uint32_t arg = *(uint32_t *)(self + 0x188) + 1;
            uint32_t data_ptr = *(uint32_t *)((uint8_t *)guest_frame() + 0x10);
            uint32_t r = CALL_CDECL(0x402590, arg);
            CALL_THIS(0x563110, data_ptr, r);

            uint32_t dp1 = *(uint32_t *)((uint8_t *)guest_frame() + 0x10);
            uint32_t r2 = CALL_CDECL(0x40f650, 1);
            *(uint32_t *)((uint8_t *)(uintptr_t)dp1 + 0x1c) = r2;

            uint32_t dp2 = *(uint32_t *)((uint8_t *)guest_frame() + 0x10);
            *(uint8_t *)((uint8_t *)(uintptr_t)dp2 + 0x58) = 1;

            uint32_t dp3 = *(uint32_t *)((uint8_t *)guest_frame() + 0x10);
            CALL_THIS(0x5630f0, dp3, 0x12);

            uint32_t dp4 = *(uint32_t *)((uint8_t *)guest_frame() + 0x10);
            *(uint32_t *)((uint8_t *)(uintptr_t)dp4 + 0x24) = 0x80ff80;

            uint32_t dp5 = *(uint32_t *)((uint8_t *)guest_frame() + 0x10);
            *(uint32_t *)((uint8_t *)(uintptr_t)dp5 + 0x4) = *(uint32_t *)(self + 0x2c);

            uint32_t sub = (uint32_t)(uintptr_t)(self + 0x174);
            uint32_t dpC = *(uint32_t *)((uint8_t *)guest_frame() + 0x10);
            uint32_t vtbl1 = *(uint32_t *)(uintptr_t)sub;
            CALL_THIS(((uint32_t *)(uintptr_t)vtbl1)[1], sub, dpC);

            uint32_t vtbl2 = *(uint32_t *)(uintptr_t)sub;
            CALL_THIS(((uint32_t *)(uintptr_t)vtbl2)[3], sub);

            uint32_t vtbl3 = *(uint32_t *)(uintptr_t)sub;
            CALL_THIS(((uint32_t *)(uintptr_t)vtbl3)[4], sub, 0xffffffff);

            sr->vtbl = 0x5da904;
            uint32_t next = sr->next;
            if (next != 0) {
                if (next == (uint32_t)(uintptr_t)sr) {
                    uint32_t obj = sr->obj;
                    if (obj != 0) {
                        uint32_t ovtbl = *(uint32_t *)(uintptr_t)obj;
                        CALL_THIS(((uint32_t *)(uintptr_t)ovtbl)[0], obj, 1);
                        return;
                    }
                } else {
                    uint32_t prev = sr->prev;
                    *(uint32_t *)((uint8_t *)(uintptr_t)next + 0xc) = prev;
                    *(uint32_t *)((uint8_t *)(uintptr_t)prev + 0x8) = next;
                }
            }
        }
    }
}
