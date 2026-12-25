#include "../decomp.h"

/* one-time release/cleanup of a global reference-counted buffer */
GAME_FN(0x540d70, CDECLCALL, void, CurrentDir_Destroy, (void)) {
    uint8_t flag = Path_ExitGuards;

    if ((flag & 1) == 0) {
        Path_ExitGuards = flag | 1;

        uint32_t ptr = Path_CurrentDirText;
        if (ptr != 0) {
            uint8_t ref = *(uint8_t *)(ptr - 1);
            if (ref == 0 || ref == 0xff) {
                CALL(Mem_Free, ptr - 1);
            } else {
                *(uint8_t *)(ptr - 1) = (uint8_t)(ref - 1);
            }
        }

        Path_CurrentDirText = 0;
        Path_CurrentDirLength = 0;
        Path_CurrentDirRoom = 0;
    }
}
