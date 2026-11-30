#include "../decomp.h"

/* calls virtual methods at offsets 0x24, 0x00, and 0x28 on obj */
GAME_FN(0x565050, CDECLCALL, void, sub_565050, (void *obj)) {
    CALL_THIS((*(uint32_t **)obj)[9], obj);
    CALL_THIS((*(uint32_t **)obj)[0], obj);
    CALL_THIS((*(uint32_t **)obj)[10], obj);
}
