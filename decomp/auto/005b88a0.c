#include "../types/cursor.h"

/* keeps where the cursor is now, to come back to later */
GAME_FN(0x5b88a0, CDECLCALL, void, Cursor_Remember, (void)) {
    CURSOR.old.player = CURSOR.now.player;
    CURSOR.old.place = CURSOR.now.place;
    CURSOR.old.index = CURSOR.now.index;
}
