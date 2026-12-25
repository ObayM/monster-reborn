#include "../decomp.h"

/* Like the update, but ends on the screen's third method. */
GAME_FN(0x55c9d0, THISCALL, uint32_t, SceneStack_RunSlot8, (uint8_t *self, uint32_t update_arg))
{
    uint8_t *gf = (uint8_t *)guest_frame();
    uint32_t scratch;

    for (;;) {
        scratch = 0;
        uint32_t command = *(uint32_t *)(self + 0x14);
        uint32_t action = command - 1u;
        *(uint32_t *)(self + 0x14) = scratch;

        if (action <= 4u) {
            switch (action) {
            case 0: {
                uint32_t scene_vtbl = *(uint32_t *)(self + 0x1c);
                CALL_THIS(*(uint32_t *)(uintptr_t)(scene_vtbl + 4), (void *)(self + 0x1c));

                uint32_t argument = *(uint32_t *)(self + 0x18);
                uint32_t self_vtbl = *(uint32_t *)self;
                CALL_THIS(*(uint32_t *)(uintptr_t)(self_vtbl + 0x34), self, argument);
                break;
            }
            case 1: {
                uint32_t scene_vtbl = *(uint32_t *)(self + 0x1c);
                CALL_THIS(*(uint32_t *)(uintptr_t)(scene_vtbl + 4), (void *)(self + 0x1c));

                CALL(SceneRef_Construct, (void *)(gf + 0x20), scratch, scratch);

                uint32_t current_id = *(uint32_t *)(self + 0x2c);
                *(volatile uint32_t *)(gf + 0x30) = current_id;
                CALL(Deque_PushBack, (void *)(self + 0x30), (void *)(gf + 0x20));

                uint32_t argument = *(uint32_t *)(self + 0x18);
                uint32_t self_vtbl = *(uint32_t *)self;
                CALL_THIS(*(uint32_t *)(uintptr_t)(self_vtbl + 0x34), self, argument);

                *(volatile uint32_t *)(gf + 0x20) = ADDR(SceneRef_Vtable);
                CALL(SharedRef_ReleaseScene, (void *)(gf + 0x20));
                *(volatile uint32_t *)(gf + 0x20) = ADDR(BaseRef_Vtable);
                break;
            }
            case 2: {
                CALL(Deque_PushBack, (void *)(self + 0x30), (void *)(self + 0x1c));

                uint32_t argument = *(uint32_t *)(self + 0x18);
                uint32_t self_vtbl = *(uint32_t *)self;
                CALL_THIS(*(uint32_t *)(uintptr_t)(self_vtbl + 0x34), self, argument);
                break;
            }
            case 3: {
                uint32_t scene_vtbl = *(uint32_t *)(self + 0x1c);
                CALL_THIS(*(uint32_t *)(uintptr_t)(scene_vtbl + 4), (void *)(self + 0x1c));

                uint32_t old_id = *(uint32_t *)(self + 0x2c);
                if (*(uint32_t *)(self + 0x5c) != scratch) {
                    *(volatile uint32_t *)(gf + 0x10) = *(uint32_t *)(self + 0x44);
                    *(volatile uint32_t *)(gf + 0x14) = *(uint32_t *)(self + 0x48);
                    *(volatile uint32_t *)(gf + 0x18) = *(uint32_t *)(self + 0x4c);
                    *(volatile uint32_t *)(gf + 0x1c) = *(uint32_t *)(self + 0x50);

                    CALL(Deque_Seek, (void *)(gf + 0x10), 0xffffffffu);

                    uint32_t entry = *(volatile uint32_t *)(gf + 0x18);
                    scratch = entry;
                    CALL(SharedRef_Assign, (void *)(self + 0x1c), entry);

                    *(uint32_t *)(self + 0x2c) =
                        *(uint32_t *)((uint8_t *)(uintptr_t)scratch + 0x10);

                    if (*(uint32_t *)(self + 0x4c) == *(uint32_t *)(self + 0x44)) {
                        CALL(Deque_DropBackBlock, (void *)(self + 0x30));
                    }

                    if (*(uint32_t *)(self + 0x5c) != 0) {
                        uint32_t dropped_entry = *(uint32_t *)(self + 0x4c) - 0x14u;
                        *(uint32_t *)(self + 0x4c) = dropped_entry;
                        CALL(SceneRef_Delete, (void *)(uintptr_t)dropped_entry, 0);
                    }

                    uint32_t count = *(uint32_t *)(self + 0x5c) - 1u;
                    *(uint32_t *)(self + 0x5c) = count;
                    if (count == 0) {
                        CALL(Deque_DropBackBlock, (void *)(self + 0x30));
                    }

                    uint32_t scene_ptr = *(uint32_t *)(self + 0x20);
                    if (scene_ptr == 0) {
                        uint32_t self_vtbl = *(uint32_t *)self;
                        uint32_t argument = *(uint32_t *)(self + 0x2c);
                        CALL_THIS(*(uint32_t *)(uintptr_t)(self_vtbl + 0x34), self, argument);

                        scene_ptr = *(uint32_t *)(self + 0x20);
                        if (scene_ptr != 0) {
                            uint8_t *scene = (uint8_t *)(uintptr_t)scene_ptr;
                            uint32_t scene_vtbl = *(uint32_t *)scene;
                            CALL_THIS(*(uint32_t *)(uintptr_t)(scene_vtbl + 0x10), scene, old_id);
                        }
                    } else {
                        uint8_t *scene = (uint8_t *)(uintptr_t)scene_ptr;
                        uint32_t scene_vtbl = *(uint32_t *)scene;
                        CALL_THIS(*(uint32_t *)(uintptr_t)(scene_vtbl + 0x10), scene, old_id);
                    }
                }
                break;
            }
            case 4:
                return 1;
            }
        }

        {
            uint32_t scene_ptr = *(uint32_t *)(self + 0x20);
            if (scene_ptr != 0) {
                uint8_t *scene = (uint8_t *)(uintptr_t)scene_ptr;
                uint32_t scene_vtbl = *(uint32_t *)scene;
                CALL_THIS(*(uint32_t *)(uintptr_t)(scene_vtbl + 8), scene, update_arg);
            }
        }

        if (*(uint32_t *)(self + 0x14) != 0) {
            continue;
        }
        return 0;
    }
}
