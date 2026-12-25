#include "../decomp.h"

/* has the dialog's text freed when the program exits */
GAME_FN(0x5bf530, CDECLCALL, uint32_t, Dialog_FreeTextAtExit, (void)) {
    return CALL(Exit_Register, AT_Dialog_FreeText);
}
