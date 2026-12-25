#include "../types/scene_stack.h"

/* Like the update, but ends on the screen's third method. */
GAME_FN(0x55c9d0, THISCALL, uint32_t, SceneStack_RunSlot8, (SceneStack *self, uint32_t update_arg))
{
    uint8_t *gf = (uint8_t *)guest_frame();
    uint32_t scratch;

    for (;;) {
        scratch = 0;
        uint32_t command = self->command;
        uint32_t action = command - 1u;
        self->command = scratch;

        if (action <= 4u) {
            switch (action) {
            case 0: { /* SCENES_GO_TO: drop the current screen and load the new one */
                uint32_t scene_vtbl = self->current.scene.vtbl;
                CALL_THIS(*(uint32_t *)(uintptr_t)(scene_vtbl + 4), &self->current.scene);

                uint32_t argument = self->argument;
                uint32_t self_vtbl = *(uint32_t *)self;
                CALL_THIS(*(uint32_t *)(uintptr_t)(self_vtbl + 0x34), self, argument);
                break;
            }
            case 1: { /* SCENES_CALL_UNLOADING: as above, but the old screen stays in the history */
                uint32_t scene_vtbl = self->current.scene.vtbl;
                CALL_THIS(*(uint32_t *)(uintptr_t)(scene_vtbl + 4), &self->current.scene);

                CALL(SceneRef_Construct, (void *)(gf + 0x20), scratch, scratch);

                uint32_t current_id = self->current.id;
                *(volatile uint32_t *)(gf + 0x30) = current_id;
                CALL(Deque_PushBack, &self->history, (void *)(gf + 0x20));

                uint32_t argument = self->argument;
                uint32_t self_vtbl = *(uint32_t *)self;
                CALL_THIS(*(uint32_t *)(uintptr_t)(self_vtbl + 0x34), self, argument);

                *(volatile uint32_t *)(gf + 0x20) = ADDR(SceneRef_Vtable);
                CALL(SharedRef_ReleaseScene, (void *)(gf + 0x20));
                *(volatile uint32_t *)(gf + 0x20) = ADDR(BaseRef_Vtable);
                break;
            }
            case 2: { /* SCENES_CALL: the current screen itself goes into the history */
                CALL(Deque_PushBack, &self->history, &self->current);

                uint32_t argument = self->argument;
                uint32_t self_vtbl = *(uint32_t *)self;
                CALL_THIS(*(uint32_t *)(uintptr_t)(self_vtbl + 0x34), self, argument);
                break;
            }
            case 3: { /* SCENES_RETURN: bring back the screen on top of the history */
                uint32_t scene_vtbl = self->current.scene.vtbl;
                CALL_THIS(*(uint32_t *)(uintptr_t)(scene_vtbl + 4), &self->current.scene);

                uint32_t old_id = self->current.id;
                if (self->history.count != scratch) {
                    /* a scratch cursor over the history's last block, walked one entry back */
                    *(volatile uint32_t *)(gf + 0x10) = (uint32_t)self->history.last.block;
                    *(volatile uint32_t *)(gf + 0x14) = (uint32_t)self->history.last.block_end;
                    *(volatile uint32_t *)(gf + 0x18) = (uint32_t)self->history.last.at;
                    *(volatile uint32_t *)(gf + 0x1c) = (uint32_t)self->history.last.map;

                    CALL(Deque_Seek, (void *)(gf + 0x10), 0xffffffffu);

                    uint32_t entry = *(volatile uint32_t *)(gf + 0x18);
                    scratch = entry;
                    CALL(SharedRef_Assign, &self->current.scene, entry);

                    self->current.id = *(uint32_t *)((uint8_t *)(uintptr_t)scratch + 0x10);

                    if (self->history.last.at == self->history.last.block) {
                        CALL(Deque_DropBackBlock, &self->history);
                    }

                    if (self->history.count != 0) {
                        SceneEntry *dropped_entry = self->history.last.at - 1;
                        self->history.last.at = dropped_entry;
                        CALL(SceneRef_Delete, dropped_entry, 0);
                    }

                    uint32_t count = self->history.count - 1u;
                    self->history.count = count;
                    if (count == 0) {
                        CALL(Deque_DropBackBlock, &self->history);
                    }

                    void *scene_ptr = self->current.scene.obj;
                    if (scene_ptr == NULL) {
                        uint32_t self_vtbl = *(uint32_t *)self;
                        uint32_t argument = self->current.id;
                        CALL_THIS(*(uint32_t *)(uintptr_t)(self_vtbl + 0x34), self, argument);

                        scene_ptr = self->current.scene.obj;
                        if (scene_ptr != NULL) {
                            uint8_t *scene = (uint8_t *)scene_ptr;
                            uint32_t scene_vtbl = *(uint32_t *)scene;
                            CALL_THIS(*(uint32_t *)(uintptr_t)(scene_vtbl + 0x10), scene, old_id);
                        }
                    } else {
                        uint8_t *scene = (uint8_t *)scene_ptr;
                        uint32_t scene_vtbl = *(uint32_t *)scene;
                        CALL_THIS(*(uint32_t *)(uintptr_t)(scene_vtbl + 0x10), scene, old_id);
                    }
                }
                break;
            }
            case 4: /* SCENES_QUIT */
                return 1;
            }
        }

        void *scene_ptr = self->current.scene.obj;
        if (scene_ptr != NULL) {
            uint8_t *scene = (uint8_t *)scene_ptr;
            uint32_t scene_vtbl = *(uint32_t *)scene;
            CALL_THIS(*(uint32_t *)(uintptr_t)(scene_vtbl + 8), scene, update_arg);
        }

        if (self->command != 0) {
            continue;
        }
        return 0;
    }
}
