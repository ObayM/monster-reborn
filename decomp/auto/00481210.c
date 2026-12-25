#include "../decomp.h"

/* returns whether the global object's virtual method at vtable+4 yields low byte 1 */
GAME_FN(0x481210, CDECLCALL, uint32_t, sub_481210, (void)) {
    uint32_t obj = GAME_VAR(uint32_t, Phase_Buttons);
    uint32_t r = CALL_THIS(*(uint32_t *)(*(uint32_t *)obj + 4), (void *)obj);
    return ((r & 0xff) == 1) ? 1 : 0;
}
