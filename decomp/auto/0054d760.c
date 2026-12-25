#include "../decomp.h"

/* A new empty surface from the override factory, or by the screen mode. */
GAME_FN(0x54d760, CDECLCALL, uint32_t, Surface_MakeNew, (void)) {
    uint32_t *obj = GAME_VAR(uint32_t *, ADDR(Surface_Factory));
    uint32_t kind;
    uint32_t mem;
    if (obj != NULL) {
        return CALL_THIS(((uint32_t *)obj[0])[0], obj);
    }
    kind = CALL(ThreadTable_GetDisplayKind);
    if (kind == 2) {
        mem = CALL(Mem_Alloc, 0xc);
        if (mem != 0) {
            return CALL(CanvasRef_Construct, mem);
        }
    } else if (kind == 3) {
        mem = CALL(Mem_Alloc, 0x80);
        if (mem != 0) {
            return CALL(Surface_Construct, mem);
        }
    }
    return 0;
}
