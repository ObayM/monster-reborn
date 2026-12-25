#include "../types/scene_stack.h"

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
