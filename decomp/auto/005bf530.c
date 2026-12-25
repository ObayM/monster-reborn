#include "../decomp.h"

/* forwards to function Exit_Register with the address of function Dialog_FreeText as its argument */
GAME_FN(0x5bf530, CDECLCALL, uint32_t, Dialog_FreeTextAtExit, (void)) {
    return CALL(Exit_Register, AT_Dialog_FreeText);
}
