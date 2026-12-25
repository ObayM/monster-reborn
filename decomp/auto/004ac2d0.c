#include "../pixels.h"
#include "../types/surface.h"

/* constructor: stores two bytes, then allocates a sentinel node (created once, global) and a self-linked node */
GAME_FN(0x4ac2d0, THISCALL, uint32_t, SurfaceSet_Construct, (SurfaceSet *self, uint8_t *less_src, uint8_t *alloc_src)) {
    uint32_t lock = (uint32_t)alloc_src;

    self->alloc = *alloc_src;
    self->less = *less_src;
    self->multi = 0;
    CALL(CritSec_Enter, &lock);
    if (Surface_RegistryNil == NULL) {
        uint32_t *empty_node = (uint32_t *)CALL(Mem_Alloc, 0x14);
        empty_node[1] = 0;
        empty_node[4] = 1;
        Surface_RegistryNil = (uint32_t)empty_node;
        empty_node[0] = 0;
        empty_node = (uint32_t *)Surface_RegistryNil;
        empty_node[2] = 0;
    }
    Surface_RegistryNilUsers++;
    uint32_t sentinel = Surface_RegistryNil;
    uint32_t *node = (uint32_t *)CALL(Mem_Alloc, 0x14);
    node[1] = sentinel;
    node[4] = 0;
    self->head = (uint32_t)node;
    self->count = 0;
    node[0] = (uint32_t)node;
    node = (uint32_t *)self->head;
    node[2] = (uint32_t)node;
    CALL_THIS(AT_CritSec_Leave, &lock);
    return (uint32_t)self;
}
