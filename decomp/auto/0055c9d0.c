#include "../decomp.h"

/* Like the update, but ends on the screen's third method. */
GAME_FN(0x55c9d0, THISCALL, uint32_t, SceneStack_RunSlot8, (uint8_t *self, uint32_t param_2))
{
    uint8_t *gf = (uint8_t *)guest_frame();
    uint32_t ebx;

    for (;;) {
        ebx = 0;
        uint32_t old_state = *(uint32_t *)(self + 0x14);
        uint32_t idx = old_state - 1u;
        *(uint32_t *)(self + 0x14) = ebx;

        if (idx <= 4u) {
            switch (idx) {
            case 0: {
                uint32_t vt = *(uint32_t *)(self + 0x1c);
                CALL_THIS(*(uint32_t *)(uintptr_t)(vt + 4), (void *)(self + 0x1c));

                uint32_t arg = *(uint32_t *)(self + 0x18);
                uint32_t vself = *(uint32_t *)self;
                CALL_THIS(*(uint32_t *)(uintptr_t)(vself + 0x34), self, arg);
                break;
            }
            case 1: {
                uint32_t vt = *(uint32_t *)(self + 0x1c);
                CALL_THIS(*(uint32_t *)(uintptr_t)(vt + 4), (void *)(self + 0x1c));

                CALL(SceneRef_Construct, (void *)(gf + 0x20), ebx, ebx);

                uint32_t eax = *(uint32_t *)(self + 0x2c);
                *(volatile uint32_t *)(gf + 0x30) = eax;
                CALL(Deque_PushBack, (void *)(self + 0x30), (void *)(gf + 0x20));

                uint32_t arg = *(uint32_t *)(self + 0x18);
                uint32_t vself = *(uint32_t *)self;
                CALL_THIS(*(uint32_t *)(uintptr_t)(vself + 0x34), self, arg);

                *(volatile uint32_t *)(gf + 0x20) = STR(0x5da678, "@'A");
                CALL(SharedRef_ReleaseScene, (void *)(gf + 0x20));
                *(volatile uint32_t *)(gf + 0x20) = ADDR(SharedRef_BaseVtable);
                break;
            }
            case 2: {
                CALL(Deque_PushBack, (void *)(self + 0x30), (void *)(self + 0x1c));

                uint32_t arg = *(uint32_t *)(self + 0x18);
                uint32_t vself = *(uint32_t *)self;
                CALL_THIS(*(uint32_t *)(uintptr_t)(vself + 0x34), self, arg);
                break;
            }
            case 3: {
                uint32_t vt = *(uint32_t *)(self + 0x1c);
                CALL_THIS(*(uint32_t *)(uintptr_t)(vt + 4), (void *)(self + 0x1c));

                uint32_t saved2c = *(uint32_t *)(self + 0x2c);
                if (*(uint32_t *)(self + 0x5c) != ebx) {
                    *(volatile uint32_t *)(gf + 0x10) = *(uint32_t *)(self + 0x44);
                    *(volatile uint32_t *)(gf + 0x14) = *(uint32_t *)(self + 0x48);
                    *(volatile uint32_t *)(gf + 0x18) = *(uint32_t *)(self + 0x4c);
                    *(volatile uint32_t *)(gf + 0x1c) = *(uint32_t *)(self + 0x50);

                    CALL(Deque_Seek, (void *)(gf + 0x10), 0xffffffffu);

                    uint32_t v18 = *(volatile uint32_t *)(gf + 0x18);
                    ebx = v18;
                    CALL(SharedRef_Assign, (void *)(self + 0x1c), v18);

                    *(uint32_t *)(self + 0x2c) =
                        *(uint32_t *)((uint8_t *)(uintptr_t)ebx + 0x10);

                    if (*(uint32_t *)(self + 0x4c) == *(uint32_t *)(self + 0x44)) {
                        CALL(Deque_DropBackBlock, (void *)(self + 0x30));
                    }

                    if (*(uint32_t *)(self + 0x5c) != 0) {
                        uint32_t newptr = *(uint32_t *)(self + 0x4c) - 0x14u;
                        *(uint32_t *)(self + 0x4c) = newptr;
                        CALL(SceneRef_Delete, (void *)(uintptr_t)newptr, 0);
                    }

                    uint32_t count = *(uint32_t *)(self + 0x5c) - 1u;
                    *(uint32_t *)(self + 0x5c) = count;
                    if (count == 0) {
                        CALL(Deque_DropBackBlock, (void *)(self + 0x30));
                    }

                    uint32_t obj_raw = *(uint32_t *)(self + 0x20);
                    if (obj_raw == 0) {
                        uint32_t vself = *(uint32_t *)self;
                        uint32_t arg = *(uint32_t *)(self + 0x2c);
                        CALL_THIS(*(uint32_t *)(uintptr_t)(vself + 0x34), self, arg);

                        obj_raw = *(uint32_t *)(self + 0x20);
                        if (obj_raw != 0) {
                            uint8_t *obj = (uint8_t *)(uintptr_t)obj_raw;
                            uint32_t ovt = *(uint32_t *)obj;
                            CALL_THIS(*(uint32_t *)(uintptr_t)(ovt + 0x10), obj, saved2c);
                        }
                    } else {
                        uint8_t *obj = (uint8_t *)(uintptr_t)obj_raw;
                        uint32_t ovt = *(uint32_t *)obj;
                        CALL_THIS(*(uint32_t *)(uintptr_t)(ovt + 0x10), obj, saved2c);
                    }
                }
                break;
            }
            case 4:
                return 1;
            }
        }

        {
            uint32_t obj_raw = *(uint32_t *)(self + 0x20);
            if (obj_raw != 0) {
                uint8_t *obj = (uint8_t *)(uintptr_t)obj_raw;
                uint32_t ovt = *(uint32_t *)obj;
                CALL_THIS(*(uint32_t *)(uintptr_t)(ovt + 8), obj, param_2);
            }
        }

        if (*(uint32_t *)(self + 0x14) != 0) {
            continue;
        }
        return 0;
    }
}
