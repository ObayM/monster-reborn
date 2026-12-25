#include "../types/music.h"

/* returns a new reference to the factory, linked into the factory's ring of references */
GAME_FN(0x490f90, THISCALL, uint32_t, Music_GetFactory, (uint8_t *self, SharedRef *node)) {
    /* the vtordisp displacement for the secondary base sits at this-4 */
    Music *object = (Music *)(self - FIELD(uint32_t, self, -4) - 0x6c);
    SharedRef *factory = &object->factory;

    SharedRef *first = factory->next;
    node->vtbl = ADDR(AudioFactoryRef_Vtable);
    if (first != 0) {
        node->next = factory;
        node->prev = factory->prev;
        factory->prev->next = node;
        factory->prev = node;
        node->obj = factory->obj;
    } else {
        node->next = NULL;
        node->prev = NULL;
        node->obj = factory->obj;
    }
    return (uint32_t)node;
}
