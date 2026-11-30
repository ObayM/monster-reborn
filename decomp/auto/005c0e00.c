#include "../decomp.h"

/* shutdown/cleanup of global resource block at 0xa53884..0xa53894; always returns 1 */
GAME_FN(0x5c0e00, CDECLCALL, uint32_t, sub_5c0e00, (void)) {
    void *local_4;
    if (GAME_VAR(uint32_t, 0xa5388c) != 0) {
        int32_t i = 0;
        int32_t off = 0;
        if ((int32_t)CALL_CDECL(0x5c09f0) > 0) {
            do {
                local_4 = (void *)(off + GAME_VAR(uint32_t, 0xa5388c));
                CALL_CDECL(0x5c0ee0, &local_4);
                i++;
                off += 0x18;
            } while (i < (int32_t)CALL_CDECL(0x5c09f0));
        }
    }
    if (GAME_VAR(uint32_t, 0xa53894) != 0) {
        CALL_CDECL(0x54a2d0, GAME_VAR(uint32_t, 0xa53894));
        GAME_VAR(uint32_t, 0xa53894) = 0;
    }
    if (GAME_VAR(uint32_t *, 0xa53884) != NULL) {
        uint32_t *obj = GAME_VAR(uint32_t *, 0xa53884);
        CALL_THIS(((uint32_t *)*obj)[5], obj, 0x7fffffff);
    }
    if (GAME_VAR(uint32_t, 0xa53888) != 0) {
        CALL_CDECL(0x54a2d0, GAME_VAR(uint32_t, 0xa53888));
        GAME_VAR(uint32_t, 0xa53888) = 0;
    }
    if (GAME_VAR(uint32_t *, 0xa53884) != NULL) {
        uint32_t *obj = GAME_VAR(uint32_t *, 0xa53884);
        CALL_THIS(((uint32_t *)*obj)[0x34 / 4], obj, 1);
        GAME_VAR(uint32_t *, 0xa53884) = NULL;
    }
    if (GAME_VAR(uint32_t, 0xa5388c) != 0) {
        CALL_CDECL(0x54a2d0, GAME_VAR(uint32_t, 0xa5388c));
        GAME_VAR(uint32_t, 0xa5388c) = 0;
    }
    if (GAME_VAR(uint32_t, 0xa53890) != 0) {
        CALL_CDECL(0x54a2d0, GAME_VAR(uint32_t, 0xa53890));
        GAME_VAR(uint32_t, 0xa53890) = 0;
    }
    return 1;
}
