#include "../decomp.h"

/* Deletes the file named by the object's normalized path; returns 1 on deletion failure, 0 on success, or -1 if no path. */
GAME_FN(0x540f90, STDCALL, uint32_t, DeleteFileResolved_540f90, (uint8_t *obj)) {
    uint8_t *frame;
    uint32_t path;
    uint32_t name;
    uint32_t deleted;
    uint32_t str;
    uint8_t ref;

    if (*(uint32_t *)(obj + 8) == 0) {
        return 0xffffffffu;
    }

    frame = (uint8_t *)guest_frame();
    CALL_CDECL(0x5422c0, frame, obj);

    path = *(uint32_t *)(frame + 4);
    name = path;
    if (name == 0) {
        name = 0x5da40c;
    }

    deleted = CALL_STD(GAME_VAR(uint32_t, 0x5da0e8), name);

    str = *(uint32_t *)(frame + 4);
    if (str != 0) {
        ref = *(uint8_t *)(str - 1);
        if (ref != 0 && ref != 0xff) {
            *(uint8_t *)(str - 1) = (uint8_t)(ref - 1);
            return (deleted == 0) ? 1u : 0u;
        }
        CALL_CDECL(0x54a2d0, str - 1);
    }

    return (deleted == 0) ? 1u : 0u;
}
