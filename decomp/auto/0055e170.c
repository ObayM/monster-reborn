#include "../types/sound.h"

/* hands out the shared reference at this+0x28 as a new node linked into its ring */
GAME_FN(0x55e170, THISCALL, uint32_t, Sound_GetSource, (Sound *sound, SharedRef *node)) {
    node->vtbl = ADDR(AudioFactoryRef_Vtable);
    if (sound->source.next != 0) {
        node->next = &sound->source;
        SharedRef *last = sound->source.prev;
        node->prev = last;
        last->next = node;
        sound->source.prev = node;
        node->obj = sound->source.obj;
    } else {
        node->next = 0;
        node->prev = 0;
        node->obj = sound->source.obj;
    }
    return (uint32_t)node;
}
