#include "../types/canvas.h"
#include "../types/surface.h"

/* A new empty surface from the override factory, or by the screen mode. */
GAME_FN(0x54d760, CDECLCALL, uint32_t, Surface_MakeNew, (void)) {
    uint32_t factory = Surface_Factory;
    if (factory) {
        return VCALL(factory, 0);
    }

    uint32_t kind = CALL(ThreadTable_GetDisplayKind);
    if (kind == 2) {
        uint32_t ref = CALL(Mem_Alloc, sizeof(CanvasRef));
        if (ref) {
            return CALL(CanvasRef_Construct, ref);
        }
    } else if (kind == 3) {
        uint32_t surface = CALL(Mem_Alloc, sizeof(Surface));
        if (surface) {
            return CALL(Surface_Construct, surface);
        }
    }
    return 0;
}
