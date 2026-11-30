#include "../decomp.h"

/* resets state globals and deletes the global object at 0xa538ac */
GAME_FN(0x5c1a00, CDECLCALL, uint32_t, sub_5c1a00, (void)) {
    void **obj = GAME_VAR(void **, 0xa538ac);
    GAME_VAR(uint32_t, 0xa538a8) = 0;
    GAME_VAR(uint32_t, 0xa538b4) = 0;
    GAME_VAR(uint32_t, 0xa538b8) = 0;
    if (obj) {
        CALL_THIS(((uint32_t *)*obj)[0], obj, 1);
        GAME_VAR(void **, 0xa538ac) = NULL;
    }
    return 1;
}
