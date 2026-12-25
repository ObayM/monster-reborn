#include "../decomp.h"

/* one-time release/cleanup of a global reference-counted buffer */
GAME_FN(0x540d70, CDECLCALL, void, CurrentDir_Destroy, (void)) {
    uint8_t flag = Path_ExitGuards;

    if ((flag & 1) == 0) {
        Path_ExitGuards = flag | 1;

        uint32_t text = Path_CurrentDirText;
        if (text != 0) {
            uint8_t users = *(uint8_t *)(text - 1);
            if (users == 0 || users == 0xff) {
                CALL(Mem_Free, text - 1);
            } else {
                *(uint8_t *)(text - 1) = (uint8_t)(users - 1);
            }
        }

        Path_CurrentDirText = 0;
        Path_CurrentDirLength = 0;
        Path_CurrentDirRoom = 0;
    }
}
