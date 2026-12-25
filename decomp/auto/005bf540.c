#include "../decomp.h"

GAME_FN(0x5bf540, CDECLCALL, void, Dialog_FreeText, (void)) {
    uint32_t p = Dialog_NextTextStart;

    if (p != 0) {
        uint8_t ref = *(uint8_t *)(p - 1);
        if (ref == 0 || ref == 0xff) {
            CALL(Mem_Free, p - 1);
        } else {
            *(uint8_t *)(p - 1) = (uint8_t)(ref - 1);
        }
    }

    Dialog_NextTextStart = 0;
    Dialog_NextTextLength = 0;
    Dialog_NextTextRoom = 0;
}
