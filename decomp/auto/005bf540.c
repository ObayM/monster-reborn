#include "../decomp.h"

/* lets go of the dialog's next text and forgets it */
GAME_FN(0x5bf540, CDECLCALL, void, Dialog_FreeText, (void)) {
    uint32_t text = Dialog_NextTextStart;

    if (text != 0) {
        uint8_t users = *(uint8_t *)(text - 1);
        if (users == 0 || users == 0xff) {
            CALL(Mem_Free, text - 1);
        } else {
            *(uint8_t *)(text - 1) = (uint8_t)(users - 1);
        }
    }

    Dialog_NextTextStart = 0;
    Dialog_NextTextLength = 0;
    Dialog_NextTextRoom = 0;
}
