#include "../types/scene_stack.h"

enum { SCREEN_REF_DROP = 0x04 };
enum { SCREEN_SLOT_8 = 0x08, SCREEN_RETURNED_FROM = 0x10 };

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

        if (action <= SCENES_QUIT - 1u) {
            switch (action) {
            case SCENES_GO_TO - 1: { /* drop the current screen and load the new one */
                VCALL(&self->current.scene, SCREEN_REF_DROP);

                int32_t argument = self->argument;
                VCALL(self, SCENESTACK_LOAD, argument);
                break;
            }
            case SCENES_CALL_UNLOADING - 1: { /* as above, but the old screen stays in the history */
                VCALL(&self->current.scene, SCREEN_REF_DROP);

                CALL(SceneRef_Construct, (SceneEntry *)(gf + 0x20), scratch, scratch);

                uint32_t current_id = self->current.id;
                *(volatile uint32_t *)(gf + 0x30) = current_id;
                CALL(Deque_PushBack, &self->history, (SceneEntry *)(gf + 0x20));

                int32_t argument = self->argument;
                VCALL(self, SCENESTACK_LOAD, argument);

                *(volatile uint32_t *)(gf + 0x20) = ADDR(SceneRef_Vtable);
                CALL(SharedRef_ReleaseScene, (SceneEntry *)(gf + 0x20));
                *(volatile uint32_t *)(gf + 0x20) = ADDR(BaseRef_Vtable);
                break;
            }
            case SCENES_CALL - 1: { /* the current screen itself goes into the history */
                CALL(Deque_PushBack, &self->history, &self->current);

                int32_t argument = self->argument;
                VCALL(self, SCENESTACK_LOAD, argument);
                break;
            }
            case SCENES_RETURN - 1: { /* bring back the screen on top of the history */
                VCALL(&self->current.scene, SCREEN_REF_DROP);

                uint32_t old_id = self->current.id;
                if (self->history.count != scratch) {
                    /* a scratch cursor over the history's last block, walked one entry back */
                    *(volatile uint32_t *)(gf + 0x10) = (uint32_t)self->history.last.block;
                    *(volatile uint32_t *)(gf + 0x14) = (uint32_t)self->history.last.block_end;
                    *(volatile uint32_t *)(gf + 0x18) = (uint32_t)self->history.last.at;
                    *(volatile uint32_t *)(gf + 0x1c) = (uint32_t)self->history.last.map;

                    CALL(Deque_Seek, (DequeCursor *)(gf + 0x10), 0xffffffffu);

                    uint32_t entry = *(volatile uint32_t *)(gf + 0x18);
                    scratch = entry;
                    CALL(SharedRef_Assign, &self->current.scene, entry);

                    self->current.id = ((SceneEntry *)scratch)->id;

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

                    void *screen = self->current.scene.obj;
                    if (screen == NULL) {
                        VCALL(self, SCENESTACK_LOAD, self->current.id);

                        screen = self->current.scene.obj;
                        if (screen != NULL) {
                            VCALL(screen, SCREEN_RETURNED_FROM, old_id);
                        }
                    } else {
                        VCALL(screen, SCREEN_RETURNED_FROM, old_id);
                    }
                }
                break;
            }
            case SCENES_QUIT - 1:
                return 1;
            }
        }

        void *screen = self->current.scene.obj;
        if (screen != NULL) {
            VCALL(screen, SCREEN_SLOT_8, update_arg);
        }

        if (self->command != 0) {
            continue;
        }
        return 0;
    }
}
