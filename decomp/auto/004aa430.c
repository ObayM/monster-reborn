#include "../types/surface.h"

/* after a display change, restore every registered surface: the ones with a load option first, then all */
GAME_FN(0x4aa430, CDECLCALL, uint32_t, Surface_RestoreAll, (void)) {
    uint32_t node;
    uint32_t head;

    head = Surface_RegistryHead;
    node = FIELD(uint32_t, (void *)head, 0);
    while (node != Surface_RegistryHead) {
        Surface *surface = (Surface *)FIELD(uint32_t, (void *)node, 0xc);
        if (surface->load_option != 0)
            VCALL(surface, SURFACE_RESTORE);
        CALL(SurfaceSet_IterNext, &node);
    }

    head = Surface_RegistryHead;
    node = FIELD(uint32_t, (void *)head, 0);
    while (node != Surface_RegistryHead) {
        Surface *surface = (Surface *)FIELD(uint32_t, (void *)node, 0xc);
        VCALL(surface, SURFACE_RESTORE);
        CALL(SurfaceSet_IterNext, &node);
    }
    return 0;
}
