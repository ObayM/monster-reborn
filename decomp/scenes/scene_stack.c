/* Current screen and the ones to return to */
#include "../types/scene_stack.h"

GAME_DELETE(0x55c440, SceneStack_Delete, TextStyle_Destroy)
GAME_EMPTY_INIT(0x55c460, SceneStack_StaticInit1)

GAME_FN(0x55c490, THISCALL, int32_t, Object_GetValuePlus96, (uint8_t *self)) {
    return FIELD(int32_t, self, 0x4) + 0x60;
}

/* constructor: initializes the object, links/unlinks the temp node built from its arguments */
GAME_FN(0x55c4a0, THISCALL, uint32_t *, SceneStack_Construct,
        (SceneStack *self, uint32_t a0, uint32_t a1, uint32_t *a2, uint32_t *a3)) {
    volatile uint32_t *temp = STACK_ARGS(uint32_t, 0);   /* a0..a3 are a list node passed by value, others point at it */
    SharedRef *factory = &self->factory;
    uint32_t *next;
    int i;

    factory->obj = NULL;
    factory->vtbl = ADDR(SceneFactoryRef_Vtable);
    factory->prev = NULL;
    factory->next = NULL;
    self->current.scene.obj = NULL;
    self->current.scene.vtbl = ADDR(SceneRef_Vtable);
    self->current.scene.next = NULL;
    self->current.scene.prev = NULL;
    self->current.id = -1;
    self->history.alloc = (uint8_t)temp[0];
    for (i = 1; i < sizeof(SceneDeque) / 4; i++)
        ((uint32_t *)&self->history)[i] = 0;
    self->vtbl = ADDR(SceneStack_Vtable);
    self->argument = -1;
    self->command = 0;

    if (factory != (SharedRef *)temp) {
        VCALL(factory, 4);
        if (temp[2] != 0) {
            uint32_t *prev = (uint32_t *)temp[3];
            factory->next = (SharedRef *)temp;
            factory->prev = (SharedRef *)prev;
            prev[2] = (uint32_t)factory;
            temp[3] = (uint32_t)factory;
        }
        factory->obj = (void *)temp[1];
    }
    next = (uint32_t *)temp[2];

    for (i = 0; i < 16; i++)
        ((uint32_t *)self->unknown_60)[i] = 0;

    temp[0] = ADDR(SceneFactoryRef_Vtable);
    if (next != NULL) {
        if (next == (uint32_t *)temp) {
            CALL(Mem_Free, temp[1]);
        } else {
            next[3] = temp[3];
            ((uint32_t *)temp[3])[2] = temp[2];
        }
    }
    return (uint32_t *)self;
}

/* Asks to replace the current screen. */
GAME_FN(0x55c5c0, THISCALL, uint32_t, SceneStack_GoTo, (SceneStack *self, uint32_t value)) {
    self->command = SCENES_GO_TO;
    self->argument = value;
    return value;
}

/* Asks to open a screen and recreate this one on return. */
GAME_FN(0x55c5e0, THISCALL, uint32_t, SceneStack_CallUnloading, (SceneStack *self, uint32_t value)) {
    self->command = SCENES_CALL_UNLOADING;
    self->argument = value;
    return value;
}

/* Asks to open a screen and keep this one alive underneath. */
GAME_FN(0x55c600, THISCALL, uint32_t, SceneStack_Call, (SceneStack *self, uint32_t value)) {
    self->command = SCENES_CALL;
    self->argument = value;
    return value;
}

GAME_FN(0x55c620, THISCALL, void, SceneStack_Return, (SceneStack *self)) {
    self->command = SCENES_RETURN;
}

GAME_FN(0x55c630, THISCALL, void, SceneStack_Quit, (SceneStack *self)) {
    self->command = SCENES_QUIT;
}

GAME_FN(0x55c640, THISCALL, uint32_t, SceneStack_GetSceneId, (SceneStack *self)) {
    return (uint32_t)self->current.id;
}

GAME_FN(0x55c650, THISCALL, uint32_t, SceneStack_GetScene, (SceneStack *self)) {
    return (uint32_t)self->current.scene.obj;
}

/* frees the history deque: destroys each entry's scene ref, then releases each block and the map */
GAME_FN(0x55c660, THISCALL, void, SceneStack_ClearHistory, (SceneDeque *history))
{
    while (history->count != 0) {
        SceneEntry *entry = history->first.at;
        history->first.at = entry + 1;

        /* let go of the entry's scene: unlink it from the ring of refs, or destroy it if this was the last ref */
        entry->scene.vtbl = ADDR(SceneRef_Vtable);
        SharedRef *next = entry->scene.next;
        if (next != NULL) {
            if (next != &entry->scene) {
                SharedRef *prev = entry->scene.prev;
                next->prev = prev;
                prev->next = entry->scene.next;
            } else {
                void *scene = entry->scene.obj;
                if (scene != NULL)
                    CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, scene, 0), 0x1c), scene, 1);
            }
            entry->scene.prev = NULL;
            entry->scene.next = NULL;
        }
        entry->scene.obj = NULL;
        entry->scene.vtbl = ADDR(BaseRef_Vtable);

        history->count--;
        if (history->count == 0 || history->first.at == history->first.block_end) {
            SceneEntry **slot = history->first.map;
            history->first.map = slot + 1;
            CALL(Mem_Free, *slot);

            if (history->count == 0) {
                history->first.block = NULL;
                history->first.block_end = NULL;
                history->first.at = NULL;
                history->first.map = NULL;
                history->last.block = NULL;
                history->last.block_end = NULL;
                history->last.at = NULL;
                history->last.map = NULL;
                CALL(Mem_Free, history->map);
            } else {
                SceneEntry **next_slot = history->first.map;
                SceneEntry *block = *next_slot;
                history->first.block = block;
                history->first.block_end = (SceneEntry *)((uint8_t *)block + 0xff0);
                history->first.at = block;
                history->first.map = next_slot;
            }
        }
    }
}

/* makes the scene for id through the factory, puts it in the current slot and shows it */
GAME_FN(0x55c780, THISCALL, void, SceneStack_Load, (SceneStack *self, int32_t id))
{
    if (id == -1)
        return;

    void *factory = self->factory.obj;
    void *scene = (void *)VCALL(factory, 0, id);

    SharedRef *slot = &self->current.scene;
    VCALL(slot, 4);
    if (scene != NULL) {
        slot->obj = scene;
        slot->prev = slot;
        slot->next = slot;
    }

    void *loaded = self->current.scene.obj;
    FIELD(uint32_t, loaded, 0x4) = (uint32_t)self;
    loaded = self->current.scene.obj;
    VCALL(loaded, 0xc);
    self->current.id = id;
}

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

/* forwards the argument to the current scene object */
GAME_FN(0x55c9b0, THISCALL, uint32_t, SceneStack_ForwardSlot4, (SceneStack *self, uint32_t argument))
{
    uint32_t *scene = (uint32_t *)(uintptr_t)self->current.scene.obj;
    if (scene) VCALL(scene, 4, argument);
    return 0;
}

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

typedef struct SharedSlotRef SharedSlotRef;

struct SharedSlotRef {
    uint32_t *vtbl;        /* 0x00 */
    void *obj;             /* 0x04 */
    SharedSlotRef *next;   /* 0x08 */
    SharedSlotRef *prev;   /* 0x0c */
    uint32_t value;        /* 0x10 */
};
_Static_assert(offsetof(SharedSlotRef, obj) == 0x04 &&
               offsetof(SharedSlotRef, next) == 0x08 &&
               offsetof(SharedSlotRef, prev) == 0x0c &&
               offsetof(SharedSlotRef, value) == 0x10, "SharedSlotRef");

typedef struct SlotArrayOwner SlotArrayOwner;

struct SlotArrayOwner {
    uint8_t pad_00[0x48];
    uint8_t *begin;        /* 0x48 */
    uint8_t *end;          /* 0x4c */
    uint8_t pad_50[0x0c];
    uint32_t count;        /* 0x5c */
};
_Static_assert(offsetof(SlotArrayOwner, begin) == 0x48 &&
               offsetof(SlotArrayOwner, end) == 0x4c &&
               offsetof(SlotArrayOwner, count) == 0x5c, "SlotArrayOwner");

/* Inserts a shared-reference slot into the owner's circular slot storage. */
GAME_FN(0x55cbb0, THISCALL, void, SceneStack_AddHistory, (SlotArrayOwner *self, uint32_t value)) {
    SharedSlotRef temp;
    temp.vtbl = (uint32_t *)ADDR(SceneRef_Vtable);
    temp.obj = NULL;
    temp.next = NULL;
    temp.prev = NULL;
    temp.value = value;

    if (self->count != 0) {
        uint32_t end_val = (uint32_t)self->end;
        uint32_t begin_val = (uint32_t)self->begin;
        if (end_val != begin_val) {
            uint32_t next_val = end_val + 0x14;
            if (next_val == begin_val) {
                self->end = (uint8_t *)next_val;
                *(uint32_t *)((uint8_t *)guest_frame() + 0x34) = end_val;
                if (end_val != 0) {
                    CALL(SceneEntry_CopyConstruct, (uint8_t *)end_val, &temp);
                }
                CALL(Deque_AddBlock, (uint8_t *)self + 0x30);
                goto common;
            } else {
                *(uint32_t *)((uint8_t *)guest_frame() + 0x34) = end_val;
                self->end = (uint8_t *)next_val;
                if (end_val != 0) {
                    CALL(SceneRef_Copy, (uint8_t *)end_val, &temp);
                    FIELD(uint32_t, (uint8_t *)end_val, 0x10) = temp.value;
                }
                goto common;
            }
        }
    }

    CALL(Deque_AddBlock, (uint8_t *)self + 0x30);
    {
        uint32_t old_end = (uint32_t)self->end;
        self->end = (uint8_t *)(old_end + 0x14);
        CALL(SceneEntry_Copy, (uint8_t *)old_end, &temp);
    }

common:
    self->count = self->count + 1;
    temp.vtbl = (uint32_t *)ADDR(SceneRef_Vtable);
    if (temp.next != NULL) {
        if (temp.next == &temp) {
            if (temp.obj != NULL) {
                CALL_THIS(((uint32_t *)(*(void **)temp.obj))[7], temp.obj, 1);
                return;
            }
        } else {
            temp.next->prev = temp.prev;
            temp.prev->next = temp.next;
        }
    }
}

/* True while no scene is on the stack. */
GAME_FN(0x55ccf0, THISCALL, int32_t, SceneStack_IsEmpty, (SceneStack *self)) {
    return self->current.scene.obj == NULL;
}

/* Forwards to the current scene through vtable slot 0x14, false when the stack is empty. */
GAME_FN(0x55cd00, THISCALL, uint8_t, SceneStack_AskScene, (SceneStack *self)) {
    void *scene = self->current.scene.obj;
    if (!scene) {
        return 0;
    }
    return (uint8_t)VCALL(scene, 0x14);
}
