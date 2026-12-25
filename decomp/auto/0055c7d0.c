#include "../types/scene_stack.h"

/* Carries out the pending scene command, then runs the current scene until no new command is left. 1 means quit. */
GAME_FN(0x55c7d0, THISCALL, uint32_t, SceneStack_Update, (SceneStack *self, uint32_t frame)) {
    SceneEntry pushed = {0};
    uint32_t cursor[4] = {0};

    for (;;) {
        uint32_t command = self->command;
        self->command = SCENES_STAY;
        uint32_t index = command - 1;

        if (index <= 4) {
            switch (index) {
            case SCENES_GO_TO - 1: {
                VCALL(&self->current, 4);
                VCALL(self, SCENESTACK_LOAD, self->argument);
                break;
            }
            case SCENES_CALL_UNLOADING - 1: {
                VCALL(&self->current, 4);
                CALL(SceneRef_Construct, &pushed, 0, 0);
                uint32_t id = self->current.id;
                pushed.id = id;
                CALL(Deque_PushBack, &self->history, &pushed);
                VCALL(self, SCENESTACK_LOAD, self->argument);
                pushed.scene.vtbl = ADDR(SceneRef_Vtable);
                CALL(SharedRef_ReleaseScene, &pushed.scene);
                pushed.scene.vtbl = ADDR(BaseRef_Vtable);
                break;
            }
            case SCENES_CALL - 1: {
                CALL(Deque_PushBack, &self->history, &self->current);
                VCALL(self, SCENESTACK_LOAD, self->argument);
                break;
            }
            case SCENES_RETURN - 1: {
                VCALL(&self->current, 4);
                uint32_t count = self->history.count;
                uint32_t left_id = self->current.id;
                if (count != 0) {
                    cursor[0] = (uint32_t)self->history.last.block;
                    cursor[1] = (uint32_t)self->history.last.block_end;
                    cursor[2] = (uint32_t)self->history.last.at;
                    cursor[3] = (uint32_t)self->history.last.map;
                    CALL(Deque_Seek, cursor, 0xffffffff);
                    uint32_t entry = cursor[2];
                    CALL(SharedRef_Assign, &self->current, entry);
                    uint32_t id = ((SceneEntry *)entry)->id;
                    self->current.id = id;
                    if (self->history.last.at == self->history.last.block) {
                        CALL(Deque_DropBackBlock, &self->history);
                    }
                    if (self->history.count != 0) {
                        uint32_t popped = (uint32_t)self->history.last.at - sizeof(SceneEntry);
                        self->history.last.at = (SceneEntry *)popped;
                        CALL(SceneRef_Delete, popped, 0);
                    }
                    uint32_t rest = self->history.count - 1;
                    self->history.count = rest;
                    if (rest == 0) {
                        CALL(Deque_DropBackBlock, &self->history);
                    }
                    uint32_t scene = (uint32_t)self->current.scene.obj;
                    if (scene == 0) {
                        uint32_t id_again = self->current.id;
                        VCALL(self, SCENESTACK_LOAD, id_again);
                        uint32_t loaded = (uint32_t)self->current.scene.obj;
                        if (loaded != 0) {
                            VCALL(loaded, 0x10, left_id);
                        }
                    } else {
                        VCALL(scene, 0x10, left_id);
                    }
                }
                break;
            }
            case SCENES_QUIT - 1:
                return 1;
            }
        }

        uint32_t scene = (uint32_t)self->current.scene.obj;
        if (scene != 0) {
            VCALL(scene, 0, frame);
        }

        if (self->command == SCENES_STAY) {
            return 0;
        }
    }
}
